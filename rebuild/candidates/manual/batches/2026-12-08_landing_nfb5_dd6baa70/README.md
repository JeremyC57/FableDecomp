# Landing NFB5 (2026-12-08): account B's acctB_b12b7 names, the CRC table name, and the ramped-parameter binders

Four records, in this order (agent brief `pending/2026-12-06_alloc_factories/BRIEF_NFB5.md`; per-run READMEs are AGENT_README.md):

| record | rows | change |
|---|---|---|
| this (dd6baa70) | 0x006BAA70 | made-up `?OnDie@@YIXPAVCTCMapwho@@@Z` → `?DeleteData@?$CCountedPointer@VCFaction@@@@SIXPAX@Z` (Ego_r faction_manager.obj + FableWin; not an ICF fold). Clears the RELOC_NAME on B's landed 0x006B97E0. |
| `_drift` | 0x007720D0 | made-up `?MoveTowards@@YGMMMM@Z` → `?Drift@@YIMMMM@Z` (FableWin + Ego_r). For B's 0x00775350: declare `float FABLE_FASTCALL Drift(float,float,float)` extern; a second definition is LNK2005. |
| `_crc` | 10 respells (00409fd0, 006b9610, 0078ecd0, 007a7d20, 008ddad0, 008e18d0, 009ad410, 009cec60, 00af4900, 00b21a50) | 0x0129A168 is `?CRC32TAB@@3QBKB` (all three PDB sets; `g_CRCTable` is in none). engine/CCRC.h: the existing FABLE_RETAIL_CRC32TAB_PASS29 also covers the CCRC_PASS22_BODY / CCRC_BANK_STATEMENTS_PASS27 / CCRC_CALC_BODY arms (add-only; ppid over 7,474 includers, 0 differ ignoring blank lines, `_crc/logs/ppid_CCRC.txt`). |
| `_ramp` | 0x00C0B380, 0x00C38600, 0x00C3A950 respelt; 0x00C0B880, 0x00C25FF0 regraded unchanged | every landed reference to B's 0x00C0B570 is now `?SetTarget@CRampedParam@@QAEXMMM@Z` (libpk/CFader.h FABLE_RETAIL_RAMPED_PARAM_SET_TARGET_PASS29); all five witnesses verified as retail E8 calls. |

## Rulings (coordinator)
1. **Tracker base:** B landed 0x006B97E0 after the agent's base, so 0x006BAA70 moved split_fixable → agree_pdb (not standin → agree_pdb), and
   0x00668ED0's side move (F-NFB5-1) did not happen on this base. 0x00C0B570 → agree_unverified, not agree_descriptive: it is B's row, and B
   adds its descriptive line when it lands it (B's 2026-12-08 log). Final: exactly 3 moves (agree_pdb 34,170).
2. **crc's rewitness** names B's 0x006B97E0 as the new witness of `?g_CRCTable@@3PAKA 0129a168`, so it went to HAND_TABLE_CHANGES.tsv and was
   applied by the coordinator. B's row is now the last g_CRCTable user; **R-NFB5-1 is B's call**: once 0x006B97E0 defines
   FABLE_RETAIL_CRC32TAB_PASS29, the line is deleted and 0x0129A168 tracks agree_pdb.
3. **crc derived slot lines:** of 10, the 2 that equal their target's own landed self are applied (CTCDivineWrath OnCreate 0x0078F4D0,
   GetClassTypeName 0x00793320); 2 `??_E`, 2 CONFLICTs and 4 targets without a landed self are held (`_crc/DERIVED_TABLE_CHANGES_*.tsv`).
4. **FLAGS:** F-NFB5-3 (a .pyc in the shared worktree) and F-NFB5-4 (one read-only `git log` in the main checkout) are rule slips with no
   effect on what lands. F-NFB5-2 (an unreferenced NOADDR `??_GCFaction` in the dd6baa70 object) is a note.

## Table changes (for account B)
- rewitness `?g_CRCTable@@3PAKA 0129a168`: 00409fd0 → 006b97e0.
- deleted (target 00c0b570): `?Set@CSlot_00c0b380@@QAEXPAXJ0@Z`, `@Sub_Construct@20`, `?Select@CGuiTree_00c38600@@QAEXPAX00@Z`,
  `?SetTarget@CInterpolatedFloat_00c3a950@@QAEXMMM@Z`, `?SetTarget@CRampedParam@@QAEXPAXJ0@Z`. Kept: `?SetTarget@CRampedParam@@QAEXMMM@Z 00c0b570 00c0b880`.
- added: `?OnCreate@CTCDivineWrath@@UAEXXZ 0078f4d0 0078ecd0`, `?GetClassTypeName@CTCDivineWrath@@UBE?AVCCharString@@XZ 00793320 0078ecd0`.

## Coordinator checks
- run_template (R="dd6baa70 drift crc ramp"): pre 4 / 4 PASS; lander 1 + 1 + 5 landed (crc first stopped on the out-of-run witness; re-landed
  alone: 10 landed, 0 held); multi-target 21 → 21; tracker as ruling 1; pk: 0 leaf-referenced NEQ, NEQ debt lines all NEQ in HEAD's objects;
  witness PASS for all four.
- None of the 17 addresses is in UNMATCHED_ROWS.tsv.

## Open (queued `PRIORITY nfb7`)
- AGENT_NAME_FIXES.tsv: three more PDB-proven `CCountedPointer<T>::DeleteData` selves on `OnDie` (0x007A4120, 0x007F3F00, 0x009A73B0); three
  `OnDie` sharers with no known name (0x00668ED0, 0x00676720, 0x00AECCA0); 0x00C3A950's two other bound spellings; 0x00C25FF0 bound as
  `?Transfer@CTarget_00c118e0@...`; the 00c38600 self and the libpk/CAudioParamBlock.h void* slot.
