# Instructions for AI assistants working in this repository

This is a final project for CSPB 2270 (Data Structures): a
Q-learning gridworld agent written in C++.

## README-my-notes.md is written by the student only

- `README-my-notes.md` in the project root holds the student's own notes.
  **The student writes it themselves; it is not AI-generated.**
- Do **not** create, overwrite, rewrite, or "clean up" `README-my-notes.md`,
  and do not paste generated prose into it, even if asked to "draft a section".
  Put drafts in a separate file under `notes/` and tell the student where it is.
- Small mechanical fixes to `README-my-notes.md` (a broken link, a typo the student
  points at) are allowed only when the student asks for that specific change.

## The student's code files are off-limits to AI tools

- Never write or edit code in these files. The student writes them:
  - `src/cpp/code/AStar.cpp`
  - `src/cpp/code/AStar.h`
  - `src/cpp/tests/test_my_a_star.cpp`
- Guide the student instead: point to the relevant zyBooks sections and give
  short hints in chat, not finished code.

## README.md is generated and professor-facing

- `README.md` is the document the professor grades. It is generated from
  `README-my-notes.md` in the course's required section order, and may be edited
  by AI tools when the student asks.
- It opens with a note that it was generated and that `README-my-notes.md` is the
  student's own, non-AI writing. Keep that note.

## Other Markdown files may be generated

- AI tools may generate other `.md` files (besides `README.md`) (study notes, algorithm lists,
  design sketches, checklists). Put them in `notes/`, not the project root.
- Start every generated `.md` file with this line so it is clearly not
  the student's own writing:

  `> AI-generated study note — not part of the graded write-up.`

## Project context

- Language: C++ (no Python in the deliverable).
- Course requirement: the README must name the data structure implemented,
  explain it briefly, give complexity, and explain how to build/run.
- Planned environment: gridworld starting at 5x5 with a key and a door, then
  larger grids with walls.

## notes/reviewed/ is read-only for AI tools

- When the student has read a generated note, they move it into
  `notes/reviewed/`.
- Do **not** edit, overwrite, rename, move, or delete anything in
  `notes/reviewed/`. Treat those files as frozen.
- If a reviewed note needs a correction or update, write a new file in
  `notes/` (e.g. `RL_ALGORITHMS_v2.md` or `RL_ALGORITHMS_addendum.md`) and tell
  the student, so they can review it and move it in themselves.
