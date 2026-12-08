# 0x0069A2A0 CGameCameraManager::UpdateTransitions -- blocked on one ruling (match ready)

State: RELOCATION_MATCH (fg, 13 grades), test PASS (vt.py), strict vland PASS with no WARN / RELOC_ / NOT_GENUINE, pick-any 17 EQ / 0 NEQ,
payload.json + oracle.tsv written, 4 add-only overlay headers pinned (hdr/README.md), NAME_FIXES.tsv 11 lines.

Ruling needed: the source uses FABLE_FORCEINLINE on twelve row-local helpers (IsSwitchingInto<X> / SwitchInto<X>). EXTRA_RULES allows
that for a pure inline-budget residue (owner 2026-11-08, preference 3, `// Inline-budget:` on line 2), and the brief bans only a bare
`__forceinline` (line 102). The run-14 prompt says "No `__forceinline` in a row source", and EXTRA_RULES line 102 says `__forceinline`
means the FABLE_FORCEINLINE spelling, so this run does not mark it matched on its own authority.

Why no flag works (preference 2, measured): stock flags call every helper (DIFFER 258v1452); /d2inlT150 expands only the scripted one
(402v1452); /d2inlS sweep 20..1000: the GeneralCase helper needs S >= 230, and every S above the default also expands the
CCountedPointer<CBase> copy ctor at the cold manual-mode site that retail calls out of line, so the best flag result is DIFFER(1434v1452)
(v/a3.cpp with /d2inlS230). Lowering T with S240 changes nothing.

Supporting evidence: FableWin.pdb marks every helper inline (S_FRAMEPROC); retail keeps an out-of-line copy of each helper (0x0069D650..
0x0069E5D0), and this TU's emitted copies equal them byte for byte with every call target agreeing.

If allowed: land 0069a2a0.cpp as is (state matched). If not: the only flag-only candidate is DIFFER(1434v1452).
