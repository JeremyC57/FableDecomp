# Landing c32x_c1 (2026-12-11): 0x007AA880 CTCAssassinRush::IsValidTeleportPos from the Codex pass 32 return (bucket B, test ported)

Agent C32X; coordinator account A landed it with `session_kit/batch_template.sh` (route R56-2) plus the C32 wrapper gates. Unit U3 of
`batches/2026-12-11_landing_c32x_b1` cleared it (caller 0x007AA9E0 respelt to this leaf; its table line replaced). Codex's source is used
unchanged. Agent README: AGENT_README.md.

| address | row | grade |
|---|---|---|
| 0x007AA880 | CTCAssassinRush::IsValidTeleportPos (leaf `?IsValidTeleportPos@CTCAssassinRush@@AAE_NABVC3DVector@@0ABVCWorldMap@@PBVCTCPhysicsBase@@M@Z`, Ego_r + FableWin) | RELOCATION_MATCH |

## Test port (bucket B)
Codex's test reached the private member through `/alternatename` and included `../../respell/007aa9e0/007aa9e0_test.cpp` (the caller, through
four more linker aliases). The port: defines `FABLE_TEST_LINK_SUBJECT` so the declarations come from the shared headers; calls the private member
through a member pointer taken in an explicit instantiation (access is not checked there), so no linker pragma remains; and drops the caller part
(0x007AA9E0 keeps its own landed test). The row's own loop is unchanged: 2048 cases PASS. It keeps Codex's models of the row's callees.

## Gates
- **Agent (evidence/):** strict (headers + leaf) and plain on the row's own `// Flags:`; test PASS; purity genuine (source and test), no banned
  text; pk_all 11 EQ, 67 NOADDR, 0 NEQ; objcheck9 0 bad; full-definer /FORCE link 12 definers, 0 duplicates; no vftable.
- **Coordinator landing (logs/):** vland --land strict 1 of 1 (no swept tag); objcheck 0 bad; no table change; manifest line OK (relabel
  `_global CTCVillage_FindValidTeleportPos` -> `CTCAssassinRush IsValidTeleportPos`); multi-target 20 -> 20. The row fills its extent (no BOUNDS).
- **Tracker:** 0 moves (0x007AA880 already reads agree_pdb after b1), 0 new splits.

## Debt
- **Test models the callees** (R-HOSTMODEL, `docs/journal/2026-11/2026-11-20_ADVISOR_DECISIONS_B.md` item 5).

## Bookkeeping
The row leaves UNMATCHED_ROWS.tsv / UNMATCHED_NOW.tsv; its pass 32 RESERVED.tsv line reads `landed`.
