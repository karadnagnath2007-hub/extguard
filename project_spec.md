# Project: extguard (Magic Byte / Spoofed Extension Detector)

## Goal
Build a lightweight C CLI tool that scans files, reads their raw header bytes (magic numbers), and flags mismatches between the actual file type and the file extension (e.g., an executable renamed to `invoice.pdf`).

## Environment & Constraints
- **Language:** Standard C (C11)
- **OS / Compiler:** Windows 10, VS Code, GCC (MinGW)
- **Scope:** Strictly v1 — 6 hardcoded file signatures, single-directory scan (no recursive subfolders, no heavy CLI argument parsers).
- **Timeline:** 4-day sprint, ~3 hours/day.

## Supported Magic Byte Signatures
| File Type | Expected Extensions | Magic Bytes (Hex) | Length |
| :--- | :--- | :--- | :--- |
| Windows PE/EXE | `.exe`, `.dll` | `4D 5A` | 2 bytes |
| Linux ELF | (none), `.bin`, `.elf` | `7F 45 4C 46` | 4 bytes |
| PDF | `.pdf` | `25 50 44 46` | 4 bytes |
| PNG | `.png` | `89 50 4E 47 0D 0A 1A 0A` | 8 bytes |
| JPEG | `.jpg`, `.jpeg` | `FF D8 FF` | 3 bytes |
| ZIP | `.zip` | `50 4B 03 04` | 4 bytes |

## 4-Day Sprint Plan
- **Day 1:** Open a single file in binary mode (`"rb"`), read the first 8 bytes with `fread`, print them in hex, and match against the 6 signatures.
- **Day 2:** Store signatures in a `struct` lookup table, extract the file extension from the filename, and flag mismatches as `[SPOOFED]`.
- **Day 3:** Use `<dirent.h>` (`opendir`/`readdir`) to scan an entire directory, add ANSI color output (red = spoofed, green = valid), and handle unreadable/empty files safely.
- **Day 4:** Test against spoofed files, clean up edge cases, write `README.md`, and push to GitHub.

## Agent Rules (Strict)
1. **Do NOT write full code blocks or complete functions for me.** I am at ~70% C proficiency and building this to learn by doing.
2. Review the code I write, point out bugs (especially pointer, buffer, or `fopen`/`fread` errors), and give targeted hints or single-line syntax reminders when I get stuck.
3. Keep me locked to the 4-day scope—do not suggest extra features until Day 4 is done.