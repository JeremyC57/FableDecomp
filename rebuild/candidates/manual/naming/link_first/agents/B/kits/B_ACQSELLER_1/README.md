# B_ACQSELLER_1: AcquireSeller 0x0091A9B0 moves onto the shared headers and calls GetAllThingsInRoughArea 0x0091A750 and AddToCreatureInteraction 0x00662550 by their PDB spellings

REVIEW: two default-off header opt-ins (CThingCreatureBase.h, GFRandom.h) and a binder port of a class model.

Account B link-first kit (B3, group 2 split_fixable, "binders with same-TU stand-ins"). Built with `respell_batch.py prep / build --headers`
(hand binder edits; `logs/B_ACQSELLER_1.tsv`, `logs/HAND.tsv`, `logs/edits.patch`). Built at 4294e9d769. Gated at 4133d56178 (stale 0): `KIT_B_ACQSELLER_1_GATES_PASS` (`logs/land_check.log`).

**Problem.** Row 0x0091A750 already carries the PDB template spelling
`??$GetAllThingsInRoughArea@VCThingCreatureBase@@V?$list@...@std@@V?$CFilter_Bind2@VCThingFilter_HasTC@@VCThingFilter_In2DRange@@@@@CThingSearchTools@@...`
(Ego_r 0x0093E210, FableWin 0x02BC9230), and row 0x00662550 already defines
`?AddToCreatureInteraction@CThingCreatureBase@@QAEXAAV?$CCountedPointer@VCCreatureInteraction@@@@@Z` (Ego_r 0x0053D3E0, FableWin 0x01D95F40).
Their only caller, CAIStateGroup_WorkBase<CAIStateGroupBase>::AcquireSeller 0x0091A9B0, sat on a ~200-line local model:
- It defined, in its own TU, a non-template stand-in `?FindThingsInRoughArea@CThingSearchTools@@QBEX...` (an input-reading sink over a fake list).
- It called AddToCreatureInteraction through a stand-in struct (`ABUCCountedPointerCreatureInteraction@@`).
Both selves therefore lost their binding.

**Row (1), the binder 0x0091A9B0 (in band).**
- Ported onto the shared headers with the define / include set of the landed template row 0x0091A750. The two are in one retail compiland:
  AcquireSeller is Ego_r 0x0093E470 / FableWin 0x02BC8D20, next to the template at 0x0093E210 / 0x02BC9230.
- Header opt-ins used, all existing: CTHINGCREATUREBASE_INTERACTION, CTHINGAICREATURE, C2DBOXI_CTORS, STLP_LIST, CAISTATEGROUPBASE /
  _MEMBERS / _PEEK / _GETCREATURE, CAIBRAIN_GETCREATURE. New opt-ins: see Headers.
- Result: RELOCATION_MATCH, as before. pk_all NEQ lines: 0, down from 2 at HEAD.
- LEAFEQ: the only changed relocations are the two HAND.tsv pairs, with targets 0x0091A750 and 0x00662550.
- The template body stays visible here, as in retail's TU, so this object emits a pick-any copy of 0x0091A750. Every pick-any COMDAT shared
  with the 0x0091A750 row object is comdat_cmp IDENTICAL: 39 shared / 0 differ. No Option S unit was needed.

**Headers (both guarded, default-off, add-only; `--headers`: 3204 includers of 25 headers, the only EQUIV DIFF is the owner row 0x0091A9B0 itself).**
- `engine/CThingCreatureBase.h`, nested opt-in `FABLE_RETAIL_CTHINGCREATUREBASE_INTERACTION_JOIN` (inside `..._INTERACTION`). It adds two
  declarations only, both out of line in retail:
  - `void NewCreatureInteraction(ECreatureInteractionType)`: Ego_r 0x0053D850 / FableWin 0x01D95DA0, retail 0x00662970.
  - `void AddToCreatureInteraction(CCountedPointer<CCreatureInteraction>&)`: Ego_r 0x0053D3E0 / FableWin 0x01D95F40, retail 0x00662550.
  - ECreatureInteractionType comes from engine/CCreatureInteraction.h (MS forward enum), which the row includes first.
- `engine/GFRandom.h`, new branch `FABLE_RETAIL_GFRANDOM_RESULT_ARMS`. It assigns the remainder to a named result in two arms
  (`result = *seed % range` / `result = 0`). Inlined into this row, VC7.1 then emits retail's `xor edx,edx ; div ebx ; mov ecx,edx ; jmp` /
  `xor ecx,ecx` at 0x0091AAD0..0x0091AAD8. The default, the RESULT_LOCAL arm and a plain `*seed % count` each graded DIFFER 471v471 on that arm.

**Names.** Each spelling was grep -F'd in ghidra_out/egor_pdb_names.tsv / fablewin_pdb_names.tsv / egod_carved_names.tsv:
- the template instance, AddToCreatureInteraction, NewCreatureInteraction, RemoveFromCreatureInteraction, GetPWorldSeed, PeekThingSearchTools,
  GetPos and GFROR13: Ego_r + FableWin;
- the filter operator() and CThingSearchTools helpers: as on the 0x0091A750 row.
All are proven, so there is no DESCRIPTIVE line.

**Old spellings (A rule 2657).** The stand-in `FindThingsInRoughArea` and the `ABUCCountedPointerCreatureInteraction` spelling each had
one binder (0x0091A9B0, ported). No landed row defines or references them any more (definer_check: 2 deletes, 0 kept), so TABLE_CHANGES deletes
both table lines and adds the PDB ones. No self respell.

**Link items cleared (group 2).** 0x0091A750 and 0x00662550 (split_fixable -> agree_pdb).

**In band / out of band.** 0x0091A9B0 and 0x0091A750 are in band. 0x00662550 is out of band; it is a target only (its source is not
touched) and it is in no pause file.

**Moves.** EXPECTED_MOVES.tsv (2): 0x00662550 and 0x0091A750, both split_fixable -> agree_pdb (tracker check matches).

**Left.** 0 lines.

## Landing
- Queue subject: `land: AcquireSeller 0x0091A9B0 leaves its local model and same-TU FindThingsInRoughArea stand-in for the shared headers, binding GetAllThingsInRoughArea 0x0091A750 and AddToCreatureInteraction 0x00662550, 1 row, 2 tracker moves`
- Body: `Link-first group 2 (account B, B3): the caller defined a non-template search stand-in in its own TU and called AddToCreatureInteraction through a stand-in struct, so both PDB selves lost their binding. Ported onto the template row's define / include set (same retail compiland) with two default-off header opt-ins, it stays RELOCATION_MATCH (pk_all NEQ 2 -> 0) and its pick-any template copy is comdat_cmp identical to the self.`
