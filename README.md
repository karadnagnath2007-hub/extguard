# extguard

A lightweight C (C11) command-line tool that scans files in the current folder, reads their first 8 raw header bytes (magic bytes), and flags mismatches between a file's real type and its filename extension (for example, a PNG or EXE renamed to `fake.pdf`).

## Features
- Scans every readable file in the current directory using `<dirent.h>` (`opendir` / `readdir`).
- Reads up to the first 8 bytes in binary mode (`"rb"`) and prints them in hex.
- Checks file headers against 6 common binary signatures using a `struct` lookup table.
- Supports multiple valid extensions per file type (including `.dll`, `.jpeg`, `.bin`, and extensionless Linux ELF files).
- Safely skips folders/unreadable items and labels 0-byte files as `[EMPTY]`.
- Guards against short files (fewer bytes read than a signature's length) before calling `memcmp`.
- Highlights results with ANSI terminal colors: green `[OK]` and red `[SPOOFED]`.

## Supported Magic Byte Signatures

| File Type | Allowed Extensions | Magic Bytes (Hex) | Length |
| :--- | :--- | :--- | :--- |
| Windows PE/EXE | `.exe`, `.dll` | `4D 5A` | 2 bytes |
| Linux ELF | `.elf`, `.bin`, *(none)* | `7F 45 4C 46` | 4 bytes |
| PDF | `.pdf` | `25 50 44 46` | 4 bytes |
| PNG | `.png` | `89 50 4E 47 0D 0A 1A 0A` | 8 bytes |
| JPEG | `.jpg`, `.jpeg` | `FF D8 FF` | 3 bytes |
| ZIP | `.zip` | `50 4B 03 04` | 4 bytes |

## Build & Run

Requires GCC (tested with MinGW on Windows 10) and a terminal that supports ANSI colors (such as VS Code's integrated terminal or Windows Terminal).

```powershell
gcc -Wall -Wextra -std=c11 main.c -o main.exe
.\main.exe
```

Place `main.exe` (or invoke its path) inside the directory you want to scan—it scans the current working directory (`.`).

## Example Output

```text
---fake.pdf---
89 50 4E 47 0D 0A 1A 0A 
File type:--- png---
real extension:---.png---
claimed extension: .pdf
[SPOOFED]

---main.exe---
4D 5A 90 00 03 00 00 00 
File type:--- windows.exe---
real extension:---.exe---
claimed extension: .exe
[OK]

---test.txt---
65 78 74 67 75 61 72 64 
File type:Unknown
claimed extension: .txt
```

## Known v1 Limitations
- Scans only the current directory (no recursive subfolder scanning or path arguments).
- Extension matching is case-sensitive (e.g., `.PDF` is not treated the same as `.pdf`).
- Only detects the 6 hardcoded signatures listed above.
