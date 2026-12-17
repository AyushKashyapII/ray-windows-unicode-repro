# ray-windows-unicode-repro

Reproduction for ray-project/ray#64222: Ray fails to start on Windows when the
Python install path contains a non-ASCII character.

Run **Actions → repro-ray-64222 → Run workflow**. Two jobs run:

- `nonascii`: venv under `C:\toΩ` (the bug case)
- `ascii`: venv under `C:\toO` (the control)

Only the `nonascii` job should fail. Check the "System ANSI code page" step
first: if it prints 65001 (UTF-8), the bug can't show up on that runner.
