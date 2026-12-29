# C_NTEXT_1 (lane 3): preparation, checks running. Work folder lanes/CB3/nx1, input lanes/CB3/in/C_NTEXT_1. Head 4c8d6bf941, 29 December
- 105 rows, all texts in nx1/v = in/.../src (made by alloc.py b1..b9.py, then fin.py). 105 of 105 EQUAL to Fable.exe (copiesonly --retail, in/.../logs/retail.tsv). 3 local classes left (no shared header has them).
- 29 headers: hdr.sh writes them into mv/inc/engine, in/.../hdr and swarm/hdr/C_NTEXT_1 (needs swarm/hdr/C_NTEXT_2/CInputEvent.diff). OVERLAPS.tsv written.
- Tables: tables.py. Tests: tests1..6.py by `python3 mkt.py OBJDIR` (0057a5a5 = t57a5a5.cpp by hand); run and error control: `bash rt.sh OBJDIR [ROWS]` (NOCTL=1 without control).
- Running: chkkit into sh2/nx1 (log nx1/chk.log), then after.sh (uc, retail, ct, hp, trk). Readers: off.sh -> off.out. README template: readme.tpl, heads.py (table of headers).
