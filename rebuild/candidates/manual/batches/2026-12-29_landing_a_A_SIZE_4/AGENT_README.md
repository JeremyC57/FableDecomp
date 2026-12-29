# A_SIZE_4: 207 rows are compiled for size, as their addresses in Fable.exe show

Account A link-first kit, part of the clean-up before the next test build. Queue subject: 207 rows are compiled for size, as their addresses in Fable.exe show.

- **What was wrong.** VC7.1 gives a function that it compiles for speed the section alignment 16, and one compiled for size the alignment 1. The linker then puts the first kind on a multiple of 16. Each of the 207 rows (0x004DFBC6 to 0x00CD2395) stands on another address in Fable.exe, so its file was compiled for size. The row was compiled for speed, and a link of the source would move it and everything behind it.
- **The change is one line in each row:** `#pragma optimize("s", on)` before the first line of the code, as more than 5,000 landed rows have it, and a comment line with the reason.
- **Nothing else changes.** Each row was compiled with and without the line: its own function and every other function of the object keep their bytes, calls and names. Only the alignment goes from 16 to 1 (gate rule R1c).
- No name, table, header or test changes. No home change. No device.
- Two outdated comments are corrected: 0x004DFBC6 said "Flags: /Os", which is no flag of the catalogue, and 0x00CD2395 said "speed TU".

Source of the list: agents/A/for_c/CLEANUP_2026-12-29/SIZE_MODE.tsv (1,323 rows measured on the objects of 4390cc42b0).
