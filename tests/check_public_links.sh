#!/bin/bash
# Fail when a public file links to or names the working record in _analysis/.
# CONTRIBUTING.md and AGENTS.md may name it: they say what belongs there.
set -euo pipefail
cd "$(dirname "$0")/.."

if ! git rev-parse --is-inside-work-tree >/dev/null 2>&1; then
    echo "check_public_links: skipped (not a git checkout)"
    exit 0
fi

# Tracked files and new files that are not ignored, outside the working record. A letter, digit
# or underscore before the name marks another identifier, such as Catch2's bootstrap_analysis.
HITS=$(git ls-files -z --cached --others --exclude-standard -- . ':!:_analysis/' \
           ':!:CONTRIBUTING.md' ':!:AGENTS.md' ':!:tests/check_public_links.sh' \
       | xargs -0 grep -n -I -s -E '(^|[^A-Za-z0-9_])_analysis' /dev/null || true)
if [ -n "$HITS" ]; then
    echo "Public files must not link to or name _analysis/:"
    echo "$HITS" | sed 's/^/  /'
    exit 1
fi
echo "check_public_links: OK"
