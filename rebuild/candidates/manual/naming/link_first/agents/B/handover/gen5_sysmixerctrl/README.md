# CSalSysMixerCtrl drafts for GEN5 (sheet SAL_SYSMIXERCTRL)

Nine row drafts and the new shared header `CSalSysMixerCtrl.h` (goes to `rebuild/include/engine/`; FullDecomp has no such header).
Evidence and symbols: `../../state/STRONG/research/sheets/SAL_SYSMIXERCTRL/` (SHEET.md, rows.tsv, tables.tsv).

Checked 2026-12-22 with pk_all/one.py, each draft at its row's path with the row's catalog flags and this header on the current shared headers: 0x00C71420 MATCH, the other
eight RELOCATION_MATCH. No tests, no gate, no comparison of the other names in the objects (SHEET.md still says "not compiled").

Older than FullDecomp: the drafts of 0x00C56370, 0x00C56490 and 0x00C56A40 start from the text before b5fa1b14ce (NE3_NR6_D) and still call the owner class
CAudioContext. Take only the edit of the +0x110 member from them and make it on the landed text, which already uses engine/CSalOpenAL.h.
0x00C55CD0 has not changed since the draft; its owner class is still the stand-in there.
