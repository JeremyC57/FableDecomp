# Landing BEH57 (2026-12-07): 17 new tier-1 rows and 9 callee-ctor respells

Six runs land: 17 new tier-1 rows in four batches, plus the 9 callee ctors three of the batches call, respelt to their PDB forms first
(R56-3). **37 tier-1 rows are left** (54 at the start of BEH57).

| record | rows | kind |
|---|---|---|
| this (nB1) | 8 CGlobal_ / CExpression_ level-script Allocs: 0x00EE90A0, 0x00EEA3E0, 0x00EEA740, 0x00EEAE70, 0x00EEBD70, 0x00EEC390, 0x00EEC750, 0x00EECEA0. No RTTI; gated by vtnortti (R56-1) | new x8 |
| `..._rS2` | 6 script ctors respelt from (PAX, CGameScriptInterface*) to the PDB (CScriptDataBase*, CGameScriptInterfaceBase&): 0x00D2A820, 0x00DC2570, 0x00E4F5B0, 0x00E5D140, 0x00D83400, 0x00EA76E0 | respell |
| `..._nS2` | 4 script Allocs: 0x00D2F5F0, 0x00DCBFD0, 0x00E54260, 0x00E62730. Add-only `_ALLOC_DECLS` opt-ins in three script headers (includer proof 35 / 35) | new x4 |
| `..._nS3` | 2 script Allocs whose classes have no header (declared in the rows): 0x00D84AF0, 0x00EA8690 | new x2 |
| `..._rM3` | 3 NCreatureMode ctors respelt from `CThing*` to the PDB `CThing&`: 0x0073FDB0, 0x00740340, 0x00741DB0. T3 nf298 line re-keyed to name the landed row instead of its 0x address (R55-1 form) | respell |
| `..._nM3` | 3 NCreatureMode Allocs (CModeSad form): 0x00742730, 0x00742850, 0x007430A0 | new x3 |

## Rulings
1. **R57-1, accepted (Option S, R48-1 / R53-1):** each nB1 Alloc defines its class ctor out of line in its own TU, as the retail compiland
   does. So it fails a VC7.1 link with that compiland's ctor and `??_G` rows, which already fail against each other at HEAD. They are rows of
   one retail object, not distinct objects; R52-1 is about distinct objects.
2. **R57-2 (lead, queued):** `CLevelScriptNoMasterBase`'s ctor 0x00CDD2F0 is landed strong, and 0x00EE9450 DebugCycle plus 3 HEAD Allocs fail a
   link against it. It is re-landed as the retail form shows, evidence first, as BEH58's item.
3. **R57-3, accepted (R37-2 / R51-C):** signature-only respells that leave strict headers failing exactly as at HEAD. The made-up signatures go,
   no output changes, and 0x00D83400 becomes strict-header clean.
4. **R57-4, accepted:** the T3 nf298 re-key, which writes the landed row by name instead of in 0x form (R55-1).

## Coordinator checks
- Header bases unchanged since the agent's worktree; the nS2 opt-ins are add-only plus pinned static asserts.
- rS2 / rM3 (land_check):
  - pre PASS; land 6 + 3, 0 held.
  - pk OK (0 new NEQ).
  - Witness OK: 2 / 2 and 6 / 6. rS2's 4 missing pairs are the vftable lines below.
- New rows (R56-2 recipe):
  - Manifest lines in the landed pool format, oracles from the exe.
  - `vland --land` under strict headers + strict leaf: RELOCATION_MATCH 8 + 4 + 2 + 3.
  - self_symbols lines added.
  - Each batch's ctor-binding table lines (vland had already written them).
  - objcheck9 0 bad on every batch.
  - Bindings multi-check unchanged from HEAD.
- Derived lines: none applied (`DERIVED_skipped.tsv`).
  - rM3's 8 lines bind made-up `?v00@` spellings.
  - rS2's 4 `??_7` lines bind the script vftables. They wait on a census of the landed objects that emit those tables, because giving a vftable
    an address exposes every landed copy of it (R41-1; queued).
- Tracker: exactly the 9 expected moves, every respelt ctor agree_unverified → agree_pdb. New rows move no tracked status.
- agree_pdb is now 34,066.

## Tier-1 count: 37 left
- Held, 3:
  - 0x00EE9450 (R57-2).
  - 0x00742710 and 0x00744250: their ctor classes also lack the NCreatureMode namespace, so the class is respelt as a unit.
- Not attempted, 34:
  - 0x0073A250 / 0x0073A2E0 / 0x00743CC0 / 0x00743F90: ctors with landed second callers.
  - CModeNull, CModeBlock and CModeWalkInAllDirections.
  - The 25 CAIStateGroup rows. Each is blocked by a vftable slot bound to a stand-in spelling, so ports of landed rows come first.
  - 0x00CD4A60 CalextestData.
  - 0x009D8690 MicroThreadReturn (R56-4).
