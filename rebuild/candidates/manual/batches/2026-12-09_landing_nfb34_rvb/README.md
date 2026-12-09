# Landing nfb34_rvb (2026-12-09, account A, agent NFB34)

Two rows, selves unchanged (0x00C71820 `?DisableReverb@CAudioContextEAX@@UAEXXZ`, 0x00C71CF0 `??1CAudioContextEAX@@QAE@XZ`, which keeps
/EHsc): both bodies now call `g_OpenAL.EAX3SetGlobal(5, &room, 4)` through the header inline chain; the row-local CAudioContext model and the
stand-in global `g_pfnEAXSet_0143bea0` are gone.
- Table: 1 delete (`?g_pfnEAXSet_0143bea0@@3P6AJPBXKKPAXK@ZA`; this row was its only binder). Tracker: 0143bea0 leaves the tracker (it is
  m_pEAXSet, +0xF0 of g_OpenAL). No header change.
- The funclet row 0x01216730 includes the parent source and was regraded: PASS (evidence/FUNCLET_01216730_REGRADE.txt).
- Inherited from HEAD: relsym 1 problem on 0x00C71CF0 (undefined `?v00@CAudioContextBase_00c71cf0@@UAEXXZ`); the stand-in class
  CAudioContextEAX stays. That retail's source called EAX3SetGlobal is inferred from the bytes only.

## Tracker gate note (coordinator)
The landing run printed `FAIL tracker: 1 moves, 1 unexpected, 1 missing` for `0143bea0 standin -> None`, listed both as not expected and
as expected-not-observed. The observed move is the expected one: land_check.py (lines 353-354) compares the tracker's Python `None` with the
text `None` read from EXPECTED_MOVES.tsv, so an address that leaves the tracker can never compare equal. Every other gate passed (post PASS
for both runs); the landing was finished by hand after reading the move. Same artefact as in nfb32 caps.
