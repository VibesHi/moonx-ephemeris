#!/bin/bash
# Check that the shared library built with -fvisibility=hidden exports only the mdc* API.
# Internal symbols in the mdc namespace must stay hidden.
set -euo pipefail
cd "$(dirname "$0")/.."
. "$(dirname "$0")/sources.sh"
mkdir -p tests/.build

OUT=tests/.build/libmdc_check.so

# Build with all shipping sources. The vendored astronomy-engine is a test-only oracle
# and must stay out of the shipped library.
SRCS="$MDC_SRCS"

clang++ -std=c++17 -O1 -shared -fPIC -fvisibility=hidden -fvisibility-inlines-hidden -I. \
    $SRCS -o "$OUT"

# Defined, external symbols; strip the platform underscore prefix; ignore linker-injected cruft.
SYMS=$(nm -gU "$OUT" 2>/dev/null || nm -g --defined-only "$OUT")
BAD=$(echo "$SYMS" | awk '{print $NF}' | sed 's/^_//' \
      | grep -vE '^(mdc[A-Z][A-Za-z]*|__.*|OBJC_.*|\.objc.*)$' || true)

echo "exported API symbols:"
echo "$SYMS" | awk '{print "  " $NF}' | sed 's/^  _/  /' | grep -E '^  mdc' || true
if [ -n "$BAD" ]; then
    echo "LEAKED non-API symbols:"
    echo "$BAD" | sed 's/^/  /'
    exit 1
fi
echo "check_exports: OK (only mdc* exported)"

# The export check misses hidden symbols. Search the full symbol table for Astronomy_*
# definitions and references, including any from a statically linked copy of the engine.
ENGINE=$(nm -a "$OUT" 2>/dev/null | grep -c 'Astronomy_' || true)
if [ "$ENGINE" -ne 0 ]; then
    echo "check_exports: FAILED — $ENGINE Astronomy_* symbols in the shipped library."
    echo "  The engine is a TEST-ONLY oracle (tests/third_party/astronomy/); it must never link in."
    exit 1
fi
echo "check_exports: OK (no Astronomy_* symbols in the shipped library)"

# Each module's public header must compile on its own as C11.
CC=$(command -v clang || command -v cc)
echo 'int main(void){return 0;}' > tests/.build/chdr.c
"$CC" -x c -std=c11 -fsyntax-only -include src/mdc.h tests/.build/chdr.c
echo "check_exports: mdc.h compiles as C11"
"$CC" -x c -std=c11 -fsyntax-only -include src/mdc_astro.h tests/.build/chdr.c
echo "check_exports: mdc_astro.h compiles as C11"
"$CC" -x c -std=c11 -fsyntax-only -include src/mdc_planets.h tests/.build/chdr.c
echo "check_exports: mdc_planets.h compiles as C11"

# The export lists below and in check_wasm_split.sh are read from "MDC_API int mdc..." lines, so a
# public function declared without MDC_API would drop out of the exports unnoticed.
UNMARKED=$(grep -nE '^[[:space:]]*[A-Za-z_][A-Za-z0-9_ ]*[ *]mdc[A-Z][A-Za-z0-9]*[[:space:]]*\(' \
               src/mdc.h src/mdc_astro.h src/mdc_planets.h | grep -v 'MDC_API' || true)
if [ -n "$UNMARKED" ]; then
    echo "check_exports: FAILED — public declarations without MDC_API:"
    echo "$UNMARKED"
    exit 1
fi
echo "check_exports: OK (every public function is declared with MDC_API)"

# The version must follow the changes since the latest release tag (CONTRIBUTING.md, Versions): a
# removed function or a changed signature needs a new major version, an added function at least a
# new minor, and any change to library code (comments aside) a new version. Once the
# characterization snapshot differs from the tag's, CHANGELOG.md must list a change for the current
# version. Changed definitions are for the reviewer. Skipped without git history or tags.
TAG=$(git describe --tags --abbrev=0 --match 'v[0-9]*' 2>/dev/null || true)
if [ -z "$TAG" ]; then
    echo "check_exports: version check skipped (no v* tag in this checkout's history)"
else
    functions_at() { # git revision, or "" for the working tree
        for h in src/mdc.h src/mdc_astro.h src/mdc_planets.h; do
            if [ -n "$1" ]; then git show "$1:$h" 2>/dev/null || true; else cat "$h"; fi
        done | grep -oE 'MDC_API int mdc[A-Za-z0-9]+' | awk '{print $3}' | sort -u
    }
    version_at() { # git revision, or "" for the working tree: prints "major minor patch"
        local text
        if [ -n "$1" ]; then text=$(git show "$1:src/mdc.h"); else text=$(cat src/mdc.h); fi
        for part in MAJOR MINOR PATCH; do
            echo "$text" | awk -v k="MDC_VERSION_$part" '$1 == "#define" && $2 == k {print $3}'
        done | paste -sd' ' -
    }
    read -r TMAJ TMIN TPAT <<< "$(version_at "$TAG")"
    read -r MAJ MIN PAT <<< "$(version_at "")"
    ADDED=$(comm -13 <(functions_at "$TAG") <(functions_at "") | paste -sd' ' -)
    REMOVED=$(comm -23 <(functions_at "$TAG") <(functions_at "") | paste -sd' ' -)
    NOW="$MAJ.$MIN.$PAT"
    if [ -n "$REMOVED" ] && [ "$MAJ" -le "$TMAJ" ]; then
        echo "check_exports: FAILED — removed since $TAG ($REMOVED); raise MDC_VERSION_MAJOR (now $NOW)"
        exit 1
    fi
    if [ -n "$ADDED" ] && [ "$MAJ" -eq "$TMAJ" ] && [ "$MIN" -le "$TMIN" ]; then
        echo "check_exports: FAILED — added since $TAG ($ADDED); raise MDC_VERSION_MINOR (now $NOW)"
        exit 1
    fi
    if [ "$(printf '%s\n%s\n' "$TMAJ.$TMIN.$TPAT" "$NOW" | sort -V | head -1)" != "$TMAJ.$TMIN.$TPAT" ]; then
        echo "check_exports: FAILED — version $NOW is lower than $TAG"
        exit 1
    fi
    python3 -I - "$TAG" "$TMAJ.$TMIN.$TPAT" "$NOW" <<'PY' || exit 1
import pathlib, re, subprocess, sys, tempfile
sys.path.insert(0, "tests")
import fingerprints  # comment-insensitive normalisation of sources

tag, tag_version, version = sys.argv[1:4]
HEADERS = ["src/mdc.h", "src/mdc_astro.h", "src/mdc_planets.h"]
problems = []


def at_tag(path):
    shown = subprocess.run(["git", "show", f"{tag}:{path}"], capture_output=True)
    return shown.stdout if shown.returncode == 0 else None


def signatures(text):
    """Each public function's parameter types, without parameter names or comments."""
    text = re.sub(r"/\*.*?\*/|//[^\n]*", " ", text, flags=re.S)
    found = {}
    for name, params in re.findall(r"MDC_API\s+int\s+(mdc\w+)\s*\(([^)]*)\)", text):
        types = []
        for param in params.split(","):
            param = re.sub(r"\s+", " ", param).strip()
            named = re.match(r"^(.*?[\s*])\s*[A-Za-z_]\w*$", param)
            types.append(re.sub(r"\s*\*\s*", "*", (named.group(1) if named else param).strip()))
        found[name] = ", ".join(types)
    return found


old = signatures("\n".join((at_tag(h) or b"").decode() for h in HEADERS))
new = signatures("\n".join(pathlib.Path(h).read_text() for h in HEADERS))
changed = sorted(n for n in old.keys() & new.keys() if old[n] != new[n])
if changed and int(version.split(".")[0]) <= int(tag_version.split(".")[0]):
    problems.append(f"signature changed since {tag} ({', '.join(changed)}); raise MDC_VERSION_MAJOR (now {version})")


def normalised_at_tag(path):
    data = at_tag(path)
    if data is None:
        return None
    with tempfile.TemporaryDirectory() as folder:
        copy = pathlib.Path(folder) / pathlib.Path(path).name
        copy.write_bytes(data)
        return fingerprints.normalize(copy)


listed = lambda *cmd: set(subprocess.run(cmd, capture_output=True, text=True, check=True).stdout.split())
paths = listed("git", "ls-tree", "-r", "--name-only", tag, "--", "src") | \
    listed("git", "ls-files", "--cached", "--others", "--exclude-standard", "--", "src")
moved = sorted(p for p in paths if normalised_at_tag(p) !=
               (fingerprints.normalize(pathlib.Path(p)) if pathlib.Path(p).is_file() else None))
if moved and version == tag_version:
    shown = ", ".join(moved[:5]) + (f" and {len(moved) - 5} more" if len(moved) > 5 else "")
    problems.append(f"library code changed since {tag} ({shown}) but the version is still {version}; "
                    "raise it (CONTRIBUTING.md, Versions)")

snapshot = "tests/goldens/engine_characterization.h"
if at_tag(snapshot) != pathlib.Path(snapshot).read_bytes():
    log = pathlib.Path("CHANGELOG.md")
    section = re.search(rf"^## {re.escape(version)}\s*$(.*?)(?=^## |\Z)", log.read_text(encoding="utf-8")
                        if log.is_file() else "", re.M | re.S)
    if not section or not re.search(r"^- ", section.group(1), re.M):
        problems.append(f"results changed since {tag} (the characterization snapshot differs) but CHANGELOG.md "
                        f"lists no change under {version}")

for problem in problems:
    print("check_exports: FAILED — " + problem)
sys.exit(1 if problems else 0)
PY
    echo "check_exports: OK (version $NOW against $TAG: ${ADDED:+added $ADDED; }${REMOVED:+removed $REMOVED; }consistent; signatures, code and changelog checked)"
fi

# The core must build and link without other modules and export exactly the functions
# declared in mdc.h. Read the declarations from the header so the check covers new functions.
# An undefined symbol must fail these links. Apple's linker refuses one in a shared library by
# default; ELF linkers (CI runs on Linux) accept it unless told otherwise.
NO_UNDEFINED=""
if [ "$(uname)" != "Darwin" ]; then NO_UNDEFINED="-Wl,-z,defs"; fi
CORE_OUT=tests/.build/libmdc_core_check.so
clang++ -std=c++17 -O1 -shared -fPIC -fvisibility=hidden -fvisibility-inlines-hidden -I. \
    $NO_UNDEFINED $MDC_CORE_SRCS -o "$CORE_OUT"
DECLARED=$(grep -oE 'MDC_API int (mdc[A-Za-z]+)' src/mdc.h | awk '{print $3}' | sort)
EXPORTED=$( (nm -gU "$CORE_OUT" 2>/dev/null || nm -g --defined-only "$CORE_OUT") | awk '{print $NF}' | sed 's/^_//' \
            | grep -E '^mdc[A-Z]' | sort)
if [ "$DECLARED" != "$EXPORTED" ]; then
    echo "check_exports: FAILED — the core-only build does not export exactly mdc.h's functions:"
    diff <(echo "$DECLARED") <(echo "$EXPORTED") || true
    exit 1
fi
echo "check_exports: OK (core builds alone and exports exactly mdc.h's $(echo "$DECLARED" | wc -l | tr -d ' ') functions)"

# And each other module links with the core alone: neither depends on the other.
for module in ASTRO PLANETS; do
    eval "MODULE_SRCS=\$MDC_${module}_SRCS"
    clang++ -std=c++17 -O1 -shared -fPIC -fvisibility=hidden -fvisibility-inlines-hidden -I. \
        $NO_UNDEFINED $MDC_CORE_SRCS $MODULE_SRCS -o "tests/.build/libmdc_${module}_check.so"
done
echo "check_exports: OK (astro and planets each link with the core alone)"
