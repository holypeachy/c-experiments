# C Experiments

A collection of small C projects. These projects are primarily for learning Linux concepts or just exploring the C language.

## Projects

- **[c-snake](./c-snake)** — The classic Snake game built with C and raylib.
  - Requires raylib
- **[tinyshell](./tinyshell)** — A minimal Unix shell, testing command execution and basic operating system interfaces.
- **[celf](./celf)** — ELF Binary inspector.
- **[myalloc](./myalloc)** — A general purpose, indexed, first-fit allocator.
  - [start, end) to avoid -1 +1 everywhere, i < len naturally works.
  - errno ENOMEM -> in case mem allocation fails
