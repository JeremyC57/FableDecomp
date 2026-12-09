# run stb7 (agent DEF66, 2026-12-09): the seven ScriptedThingBase slot forwarders 0x007E72E0 .. 0x007E7480 and the two deleting destructors 0x007E7520 / 0x006E7BD0: self respell + re-port onto the shared headers, with the vftable slot lines (PRIORITY beh71, D-DEF65-7, RN65-2, F-DEF65-9)

HAND_TABLE_CHANGES is empty. No header change (HEADERS/ absent), no test change, no catalog change. 9 rows, all ACCEPT. Independent of every other run.
**Land with `--release-t3 nf324`** (T3_PULL.tsv: the nf324 line of 0x007E7370; land_check pre reports that one hold without it).
**Read "Flag" below before landing:** binding ??_G / ??_E at 0x007E7520 / 0x006E7BD0 makes the short ??_G copies of the landed OUTOFLINE_DTOR rows read NEQ at a table address (RN66-1).

| row | old self | new self | grade |
|---|---|---|---|
| 0x007E72E0 | `?FireProjectileWeaponAtTarget@S@@QAEXH@Z` | `?FireProjectileWeaponAtTarget@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@@Z` | MATCH, strict PASS |
| 0x007E7370 | none (leaf was the binder name `?CScriptGameResourceObjectScriptedThingBase_WaitWhilePerformingTasks@@YIXPAUOuter@@@Z`) | `?WaitWhilePerformingTasks@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ` | MATCH, strict PASS |
| 0x007E7380 | `?Speak@CScriptGameResourceObjectScriptedThingBase@@QAEXHHHHHH@Z` | `?Speak@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@KW4ETextGroupSelectionMethod@@_N22@Z` | MATCH, strict PASS |
| 0x007E73A0 | `?AskHeroQuestion@S@@QAEXHHHHHHH@Z` | `?AskHeroQuestion@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@PBDABVCCharString@@22_N3@Z` | MATCH, strict PASS |
| 0x007E73B0 | `?Converse@S@@QAEXHH@Z` | `?Converse@CScriptGameResourceObjectScriptedThingBase@@UAEXABV1@PBD@Z` | MATCH, strict PASS |
| 0x007E7470 | `?WaitForEntityToFinishPerformingTasks@S@@QAEXH@Z` | `?WaitForEntityToFinishPerformingTasks@CScriptGameResourceObjectScriptedThingBase@@UAEXABV1@@Z` | MATCH, strict PASS |
| 0x007E7480 | `?Wait@S@@QAEXH@Z` | `?Wait@CScriptGameResourceObjectScriptedThingBase@@UAEXM@Z` | MATCH, strict PASS |
| 0x007E7520 | `??_GCScriptGameResourceObjectScriptedThingBaseRetail@@QAEPAXI@Z` | `??_GCScriptGameResourceObjectScriptedThingBase@@UAEPAXI@Z` | RELOCATION_MATCH, strict PASS |
| 0x006E7BD0 | `??_GCScriptGameResourceObjectMovieBase@@QAEPAXI@Z` | `??_GCScriptGameResourceObjectMovieBase@@UAEPAXI@Z` | RELOCATION_MATCH, strict PASS |

## Rows
- The seven forwarders are the recipe of the landed slot rows 0x007E72D0 / 0x007E72F0 / 0x007E7390: `FABLE_RETAIL_BASE_OBJECT`, engine/CCountedPointer.h,
  engine/CScriptGameResourceObjectScriptedThingBase.h, `PImp.Get()`, null test, the same virtual on the implementation. The header already declares all
  seven virtuals. Each `// Leaf:` is the full symbol (RN65-1). All seven matched on the first compile.
- 0x007E7520 is a thin row that includes the landed constructor row 0x007E72A0 (already on the shared header: its TU emits the implicit constructor, the
  vftable and with it the ??_G whose implicit destructor is expanded, 87 bytes). Neither row has catalog CompilerFlags (GOTCHAS nfb12_pkdtor does not apply).
- 0x006E7BD0 uses the same recipe in its own TU on engine/CScriptGameResourceObjectMovieBase.h (the landed MovieBase constructor row 0x006E7B60 is on a
  row-local model, so it is not included). Both matched on the first compile.
- Tests are self-contained, print the catalog PassPattern and are unchanged.

## Names (evidence/NAME_PROOF.tsv)
- The seven: each spelling is in ghidra_out/egor_pdb_names.tsv AND ghidra_out/fablewin_pdb_names.tsv (not in the Ego_d sets), and in ghidra_out/labels_rtti_port.tsv.
  The dword of vftable 0x0127094C at 4 * slot in Fable.exe is the row address, and the row's `jmp [eax+disp]` is 4 * slot (0x0C, 0x2C, 0x38, 0x3C, 0x40, 0x70,
  0x74). 0x007E7380 is the `unsigned long` Speak (slot 14; the `const char*` overload is the landed 0x007E7390, slot 13).
- The two deleting destructors (F-DEF65-9): slot 0 of 0x0127094C / 0x01260EF4 in the exe is 0x007E7520 / 0x006E7BD0. `??_GCScriptGameResourceObjectScriptedThingBase@@UAEPAXI@Z`
  is in fablewin_pdb_names.tsv and labels_rtti_port_dtors.tsv, the `??_E` form in egod_carved_names.tsv; `??_GCScriptGameResourceObjectMovieBase@@UAEPAXI@Z` is in
  egor_pdb_names.tsv, the `??_E` form in fablewin_pdb_names.tsv and labels_rtti_port_dtors.tsv. evidence/ALIAS_E_G.txt: in the new objects `??_E` is a COFF weak
  external whose default is the `??_G` body, so the slot name and the self are one alias pair (370 main binding lines already bind `??_E` at a `??_G` self).
  Retail's bodies are the scalar form (GOTCHAS NF424), so the self is `??_G`.

## Tables
- SELF_SYMBOLS: 9 lines (8 respells, 1 new line: 0x007E7370 had none). status MATCH x7, RELOCATION_MATCH x2; leaf_given = the full symbol.
- relabel: 007e7520 / 006e7bd0 -> `` `scalar deleting destructor' `` (GOTCHAS NF424; the catalog label has the underscore form, which is why the agent-side grade
  still prints WARN STANDIN_LEAF: the payload name comes from head/payload.json. Inference, not gated: the lander's fresh payload reads the relabelled name).
- TABLE_CHANGES: 0 deletes, 10 adds (none in main's reloc_bindings; no line exists at any of the nine targets today):
  - witness 007e7520, vftable ??_7CScriptGameResourceObjectScriptedThingBase@@6B@: slot 0 `??_E..ScriptedThingBase@@UAEPAXI@Z` -> 007e7520; slot 1
    `?Validate@CScriptGameResourceObjectScriptedThingBase@@MBEXXZ` -> 007e72c0 (its self already); slots 3, 11, 14, 15, 16, 28, 29 -> the seven rows.
  - witness 006e7bd0, vftable ??_7CScriptGameResourceObjectMovieBase@@6B@: slot 0 `??_E..MovieBase@@UAEPAXI@Z` -> 006e7bd0.
  These are the 10 lines the witness derive proposed for mainsa / mainsb (RN65-2), now with in-run witnesses.
- T3_PULL: the nf324 line of 0x007E7370 (skipped-port: "the body uses thing typed `Outer*`"), resolved by the re-port.
- CATALOG_CHANGES: none. Deleted or respelt reloc_bindings lines: none.

## Gates (evidence/)
- Grades non-strict: HEAD, new, after tables: 7 MATCH PASS + 2 RELOCATION_MATCH PASS. Strict: HEAD none of the nine passes (GENERIC_STRUCT / SHARED_HEADER_AVAILABLE
  warnings, no grade line) -> new and after: all nine PASS.
- relsym: 0 problems at HEAD, new and after.
- pk_all (worktree tables; main tables + run): no NEQ. The forwarders gain one NOADDR copy each (`CCountedPointer<..>::Get`). 0x007E7520 gains
  ??0 / ??1 CScriptGameResourceObjectScriptedThingBase EQ at 0x007E72A0 / 0x007E74D0, ??_G / ??0 CScriptGameResourceObjectBase EQ at 0x006E70A0 / 0x006E7A60 and the
  vector iterators EQ; 0x006E7BD0 the same for MovieBase (0x006E7B60 / 0x006E7B80, ~CCountedPointer EQ at 0x006E7AB0). The rest is NOADDR.
- Post simulation: 0 holds. ppcheck 9 same. purity genuine / genuine x9. passchk 0 bad.
- land_check pre: screen OK; 1 hold `007e7370 T3 nf324` (released by --release-t3 nf324). lcrest with REL=nf324: PASS.
- vtgate2 / vtmi of the nine new objects against the after tables: OK (all 30 + 2 slots; the worktree-table run in VTGATE2.txt reads BAD for 0x007E7520 only
  because it names the new spellings before the selves are respelt).
- Witness: control 10 / 10 slot lines reproduced, 0 rows with a missing pair, derive proposes 0 further lines.
- Tracker against main (fresh before) and at the worktree: 9 moves, as EXPECTED_MOVES.tsv (7 x rtti_identified -> agree_pdb, 2 x rtti_conflict -> agree_pdb).

## Flag (F-DEF66-1, RN66-1): the script Main rows after this run
evidence/VTGATE2_MAIN_ROWS_after.txt: against the after tables the landed Main objects 0x00EEA7C0 / 0x00EEA460 no longer read BAD on slots 3 .. 29 (9 / 11 BAD
slot lines before; 1 per vftable after, slot 0 only). Slot 0 stays BAD: those rows define the `..._OUTOFLINE_DTOR` opt-ins, so their own `??_G` pick-any copy
calls the destructor COMDAT (30 bytes for ScriptedThingBase, 46 for MovieBase) where retail's 0x007E7520 / 0x006E7BD0 expand it (87 bytes). Today those copies are
NOADDR (no table line names `??_G` / `??_E` there). Once this run binds them, 193 landed rows (ScriptedThingBase opt-in) and 145 (MovieBase opt-in) carry a `??_G`
copy that reads NEQ at a table address: at-HEAD debt for them, and an NF532-4 identity waiver for any later port that gains the same copy.
If that is not wanted, ALT_SEVEN_ONLY/HAND_TABLE_CHANGES.tsv is the seven-row variant: drop rows 007e7520 / 006e7bd0 (rows/, RESULTS, SELF_SYMBOLS, relabel,
EXPECTED_MOVES) and the two `??_E` lines, and apply its 8 lines by hand (witness = the landed Dig Main 0x00EEA7C0). The seven rows do not depend on the two.
