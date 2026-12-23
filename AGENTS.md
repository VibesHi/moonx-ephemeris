# Instructions for coding agents

Before changing code, generated data, tests or documentation, read
[CONTRIBUTING.md](CONTRIBUTING.md) and follow its change checklist. In addition:

- A request can be wrong, also when it comes with formulas and signatures. Judge it by
  [Judge the request first](CONTRIBUTING.md#judge-the-request-first), propose, and build after a yes.
- Never edit a generated file by hand. Find its generator (the file's header names it) and rerun it.
- Do not regenerate goldens or the characterization snapshot to make a failing test pass. Regenerate
  only for an intended change, and report what moved and by how much.
- Never edit `tests/fingerprints.tsv` or record an entry without regenerating its file. When you
  cannot regenerate it (inputs you do not have), leave `tests/fingerprints.py check` failing and
  report that, with the command that regenerates it.
- Report a figure only from a measurement you ran or a source you read during the task, with its
  era, sample size and method.
- Run `tests/run_all.sh` once before you report a branch ready to push, not at every commit. Report a
  failing check with its output, and name the checks it lists as not run; do not loosen a limit to make
  one pass.
- End with the checklist's Review step: for each row of "What each kind of change touches" that
  applies, list each file it names and say whether you updated it or why it needed no change.
- Commit on a branch, never on `master`, and name it by
  [Branches and pull requests](CONTRIBUTING.md#branches-and-pull-requests). When the maintainer pushes,
  give the exact command with the commit and the branch name, and the filled-in pull request template.
- Keep build outputs in `tests/.build/`, in the gitignored `build/` that README's CMake commands
  use, or outside the repository.
- `_analysis/` holds the project's published working record. Never link to it from a public file.
  The only public files that may name it are `AGENTS.md`, `CONTRIBUTING.md` and the check that
  enforces this, `tests/check_public_links.sh`.

## Before a push or a merge to master

Every pushed branch is public at once, and what reaches `master` stays: its history is not rewritten.
Do this once, before you call work ready to push or merge, not at every commit.

1. Run `python3 -I tests/check_publishable.py`. It takes a few seconds and finds what a rule can
   describe: documents, copyright notices, keys, machine paths, private words.
2. Read what is about to be published, `git log -p origin/master..HEAD`, for what no rule can judge:
   - **Origin.** Each new file or long passage is the project's own work, or its licence allows
     publishing it and [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md) says so. This includes text
     and tables copied into `.txt`, `.md` or code.
   - **People.** No personal data in examples, tests or notes: names, birth dates and places,
     charts, addresses. Use invented or historical data.
   - **Internal matters.** The README names the MoonX products that use the library. Nothing
     else about them, their code or the team, no quotes from conversations, no
     plans that concern only the maintainer.
   - **The repository itself.** No notes about rewriting its history, clean-ups or old commit IDs.
   - **Commit messages.** The same four points. A message says what changed and why.
   - **Exceptions.** Each new entry in `check_publishable.py` has a reason the maintainer agreed to.
3. Fix a finding in the commit that has it, while it is still local. A later commit that deletes
   the file does not remove it from the history. If it has been pushed, stop and ask the maintainer.
4. When a rule could have found it, add the rule and a test to `check_publishable.py`.
5. Report the new files with their origin, and what you found.
