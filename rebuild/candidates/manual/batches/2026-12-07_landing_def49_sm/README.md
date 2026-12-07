# Landing DEF49 (2026-12-07): the CSpecialEffectsDef ctor / ??_G / Transfer in retail's form (R48-2), and 18 CActionParam emitter ports

Four runs land (21 rows). R48-2, held at landing def48, is solved. R48-3's name binding stays held.

| record | rows | kind |
|---|---|---|
| this (sm) | 0x00454629 (ctor, self unchanged), 0x00454647 `??_GCSpecialEffectsDef@@UAEPAXI@Z` (FableWin, one PDB) and 0x0045C8C3 `?Transfer@CSpecialEffectsDef@@UAEXAAVCPersistContext@@@Z` (Ego_r + FableWin), on the shared headers. Fix: both PDBs mark `~CSubDefClassBase` compiler-generated, but the header declared `virtual ~CSubDefClassBase() { }`, and that user-declared level stopped VC7.1 /Os from inlining the derived dtor. The add-only opt-in `FABLE_RETAIL_CSUBDEFCLASSBASE_IMPLICIT_DTOR` gives retail's 44-byte `??_G` exactly. 3 table deletes (made-up binders); T3 nf303 (keyed 0x00454629) retired | port + respell |
| `..._apa` / `_apb` / `_apc` | 11 / 4 / 3 CActionParam emitter rows gain the inline-dtor opt-ins (add-only in NUISystem_CActionParamULONG.h / _State.h). Each row's own code is unchanged; only its `??_G` pick-any copies become retail's. Split three ways for land_check's 400 KB payload limit. No table change, no tracker move | port |

## Rulings
1. **Q49-1, ruled: yes, as its own run.** Both PDBs mark `~CSubDefClassBase` compiler-generated, so following owner R1 the implicit dtor becomes the
   header default. That is not add-only, so it is DEF50's run with the full includer proof (R55-3 terms). sm only opts in.
2. **Q49-2, refused:** no table line binds 0x0045C8D3's descriptive name just to fill a witness pair. A missing pair is a note, not a failure.
3. **Q49-3, not ruled yet:** the four CActionParam `??_G` names stay unbound.
   - The 17 /O2 objects (25 copies) are not booked as debt on the agent's description alone.
   - DEF50 records, per copy, whether it is what VC7.1 /O2 emits for that inline in the row's own TU, and whether retail's linker discarded it.
     The coordinator rules on that.
   - DEF50 also ports the 20 frame-pointer objects and the 4 pragma-placement objects.
4. **R49-4 (coordinator), waived: the post pk FAILs on apa (0x00571280 / 0x005729D8 / 0x00573792, `bitset<300>::test`) and apc (0x005F519F, the
   strong `GetMagicListUIComponent`).**
   - Compiled at one path, HEAD's source + headers and the landed pair differ only in the CActionParam `??_G` copies, once the compiler-local
     `$L` / `$S` / `$T` label numbers are normalised.
   - The opt-in adds code early in the TU, which renumbers labels in later COMDATs (`evidence/pk_apa_apc_label_numbering.txt`; GOTCHAS).
   - Both copies were NEQ at HEAD with the same bytes (R42-2 listed debt).
   - The witness stage then ran alone: apa 41 / 41, apc 16 / 16.

## Coordinator checks
- Headers: CSubDefClassBase.h, CSpecialEffectsDef.h, NUISystem_CActionParamULONG.h and NUISystem_CActionParamState.h are unchanged since the
  agent's worktree.
- The header changes are add-only opt-ins plus two static asserts pinned to their old lines.
- Includer proofs: 4,224 SAME (sm), 31 (ap).
- land_check pre PASS on all four; land 3 / 11 / 4 / 3, 0 held.
- pk: OK on sm and apb; apa and apc per ruling 4.
- Witness: OK on all four (sm 1 / 1 with one note pair, Q49-2).
- Derived lines:
  - 3 applied (`DERIVED_TABLE_CHANGES_applied.tsv`): `?Copy@` / `?GetSizeofClass@` / `?Transfer@CSpecialEffectsDef@@`, all PDB spellings with
    witness 0x00454629.
  - Skipped (`DERIVED_skipped.tsv`):
    - the `??_E` lines, including the CActionParam family (R48-3);
    - the descriptive `??$Transfer` line (Q49-2);
    - the `ReleaseData` line, which conflicts with 0x00578A8D's `??1CCountedPointer` self (F49-3, queued).
- Tracker: exactly 4 moves.
  - 0x004533C5 → agree_pdb, ending the map() split.
  - 0x004518E1 → agree_std.
  - 0x00454647 → agree_pdb.
  - 0x0045C8C3 → agree_pdb.
- agree_pdb is now 34,057.

## Open (`PRIORITY def50`)
- Q49-1.
- Q49-3's evidence, and the frame-pointer / pragma-placement ports.
- F49-5's six `?g_vtbl@@3HB` rows.
- 0x0041C88F / 0x00578A8D.
- 0x0045C91D.
- 0x005BF77D.
- 0x00AD94F0.
- DEF45's NAME_FIXES.
- The CTCInventoryStats FrameUpdate / ConstructScreen ports.
- F42-1 / F42-2.
- nf308, campaign runs 4-5, the CWorld rows and 0x0057A28B.
