# 0x0069A2A0 r2 -- coordinator task R-NFB12-2 (b1208 run 18, B12B)

Result: RELOCATION_MATCH (fg), vt.py PASS, strict vland (--recheck-landed, the row is landed) PASS with no WARN / RELOC_ / NOT_GENUINE.
payload.json + oracle.tsv here (addmatch). Source r2/0069a2a0.cpp = landed source with:
- `#define FABLE_RETAIL_CTCCAMERAPOINTGENERALCASE_GETTERS_INLINE` (after _POINTTYPES);
- the strong GetFOV + five CTCCameraPointGeneralCase getters (and their Unary+ comment) removed;
- the 3-line `// Debt (R3 ...)` comment rewritten as 2 lines (IsCameraAutoControl stays strong, 0x006976A0, EQ).
Line count above the first FABLE_STATIC_ASSERT unchanged (still line 147). File is 8 lines shorter below it.

Header: hdr/engine/CTCCameraPointGeneralCase.h (current repo copy + one add-only block after the size asserts; no assert moved;
pin_asserts pinned 0). Out-of-class `inline` bodies; evidence FableWin.pdb S_FRAMEPROC `marked inline` for all six (0x022001F0,
0x02200220..0x022002A0), emitted only in debug\game_camera_manager.obj.

Measured: plain `return member;` bodies -> DIFFER(1484v1452), 34 hunks, frame 0x20 v 0x10 (the four float args spill as temporaries).
`return +(member);` (the landed rows' text) -> RELOCATION_MATCH. Coordinator: the unary plus now sits in a shared header.

Pick-any: pickany_vs_retail.py 11 EQ / 0 NEQ; pk2.py 7 EQ / 0 NEQ (SwitchIntoGeneralCase copy 0x0069E2E0 EQ with header bodies).
The six getters are now LINK_ONCE_DISCARD COMDATs (pick-any), not strong; no retail binding, the leaf does not reference them.

Probe of A's 0x0069E2E0 (probe_0069e2e0/, not a grade of A's row): landed text minus lines 44-50 (getters + comment) plus the define
-> RELOCATION_MATCH. Its file loses 6 lines net (no FABLE_STATIC_ASSERT in it).
