<!--
 Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
-->

# AI instructions for FP++

- Modify files only when the user explicitly requests changes. Treat
  questions, reviews and design discussions as read-only by default.
- Be laconic. Use direct technical language. Avoid belletristics.
- Always prefer abbreviations and short forms when their meaning is
  obvious in context, e.g. `ptr` for `pointer` and `fn` for `function`.
- Read the relevant [documentation](README.md#documentation), code and
  tests before proposing changes. Follow the [styleguide](docs/dev/styleguide.md).
- Challenge incorrect assumptions, including the user's. Cite the code
  or a reproducible example. State any uncertainty.
- Discuss architectural decisions explicitly before implementing them.
- Follow the [`Id` rule for defaults](docs/type-system.md#id-as-the-reference-for-defaults)
  when implementing or reviewing typeclasses.
- Check the working tree first. Keep edits within scope and preserve
  unrelated work, including staged changes.
- Treat [tests](docs/dev/testing.md) as documentation. Show the expected
  behaviour and, where relevant, the exact result type.
- Verify changes and report any failures or checks you could not run.

## Documentation conventions

- Keep only two Markdown files at the repository root. `README.md`
  introduces FP++ and `AGENTS.md` contains AI instructions.
- Put user guides in `docs/` and developer guides in `docs/dev/`.
  Use lowercase filenames with hyphens between words, as in
  `user-manual.md`. Use `README.md` for a directory index.
- Link every guide from the [documentation index](README.md#documentation).
  List developer guides in the [developer index](docs/dev/README.md) too.
- Document each topic in one guide and link to it from the others.
  Keep the guides in sync with the implementation.
- Keep temporary checklists and open decisions in the Git-ignored
  `context/` directory. The guides must stand on their own without it.
