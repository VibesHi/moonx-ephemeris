# Instructions for coding agents

Before changing code, generated data, tests or documentation, read
[CONTRIBUTING.md](CONTRIBUTING.md) and follow its change checklist. In addition:

- Never edit a generated file by hand. Find its generator (the file's header names it) and rerun it.
- Do not regenerate goldens or the characterization snapshot to make a failing test pass. Regenerate
  only for an intended change, and report what moved and by how much.
- Never edit `tests/fingerprints.tsv` or record an entry without regenerating its file. When you
  cannot regenerate it (inputs you do not have), leave `tests/fingerprints.py check` failing and
  report that, with the command that regenerates it.
- Report a figure only from a measurement you ran or a source you read during the task, with its
  era, sample size and method.
- Run the gates in the checklist before reporting a change as done. Report a failing gate with its
  output; do not loosen a limit to make it pass.
- End with the checklist's Review step: for each row of "What each kind of change touches" that
  applies, list each file it names and say whether you updated it or why it needed no change.
- Keep build outputs in `tests/.build/`, in the gitignored `build/` that README's CMake commands
  use, or outside the repository.
- `_analysis/` holds the project's published working record. Never link to it from a public file.
  The only public files that may name it are `AGENTS.md`, `CONTRIBUTING.md` and the check that
  enforces this, `tests/check_public_links.sh`.
