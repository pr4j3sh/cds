# AGENTS.md

C package/library template (scaffolded via `npm create @pr4j3sh/frames`). Minimal, no test/lint/CI setup.

## Build

- `make` — build; `make run` — build and run; `make clean` — remove `build/`
- Outputs go to `build/` (`build/main`, objects in `build/obj/`). `build/` is gitignored — never commit it.
- Compiler is `gcc` with `CFLAGS = -Iinclude -Wall -Wextra -MMD -MP`; dependency files (`build/obj/*.d`) are auto-included so header edits trigger rebuilds.
- Objects are flattened via `notdir`; source names must not collide between `main.c` and `src/*.c`.

## Layout

- `main.c` — demo driver, not the library. `src/` holds library sources, `include/` holds public headers.
- Includes are relative-path based: `main.c` uses `"include/greet.h"`, `src/*.c` use `"../include/greet.h"` (the `-Iinclude` flag is present but the code does not rely on it). Follow this pattern for new files.

## Style

- 2-space indent, `{` on same line as the statement (K&R-ish), no comments in code.
