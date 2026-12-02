# WM4SFX unit run SFX (3 rows, two units): owner 0x00884B60 + the DISP pair 0x00881780 / 0x00883F10, header opt-in on engine/NScreenEffect_CScreenEffectPriorityStack.h

One run dir for the whole hand-back. UNITS.tsv holds two units, so each one lands or holds on its own:
- `00884b60`: the owner port that removes the V1 pick-any v NoDuplicates blocker. It needs no header change.
- `00881780` = {0x00881780, 0x00883F10}: the DISP pair that closes the 0x00883FD0 split. It needs the HEADERS/ overlay.

The NEW row 0x00881C90 (../../NEW) lands after this run with verify_and_land, and its gates were graded on top of both units.
**Apply relabel.tsv (0x00883F10) before any strict stage**: strict RELOCS grades 0x00881780 RELOC_IDENTITY on the old label.
land_scripted's recheck is non-strict, so the land stage itself passes either way.
Evidence: evidence/ (SFX owner) and evidence/DISP/ (the pair, the header, the census, the tracker). Gate summary: ../../GATES.md.

## Unit 00884b60 (owner 0x00884B60)

Lock owner WM4SFX (all three locks released at hand-back).

- Change: drop `#define FABLE_RETAIL_CSCREENEFFECTPRIORITYSTACK_SCREENFILTER_DTOR_OWNER_PASS30` and replace the out-of-line definition
  with an anonymous-namespace qualified destructor call (GOTCHAS nf86 / nf88, NF93 form of 0x0072D990, `// Fidelity: scaffolding`).
- Object HEAD v new (symcmp, every external symbol): every section RAW_EQUAL. The leaf `??1CScreenFilterEntry@...@UAE@XZ` is 83 bytes,
  4 relocations, selection NoDuplicates -> Any; the only gain is the 5-byte helper `?ReferenceScreenFilterEntryDestructor@?A0x...`.
- Test: the HEAD test is kept unchanged. It never defined the owner macro, so it already used the inline body. PASS.
- Table: the one line it witnesses (`??_7CScreenFilterEntry@..@6B@` -> 0x01278060) reproduces, so TABLE_CHANGES is empty.
- Tracker: no move of its own. name_gate PASS HEAD and new. purity genuine both. `.drectve` equal. pk `--leaf`: 2 EQ, 15 NOADDR, 0 NEQ.
- Definer link: see ../../GATES.md (B2: 0 added; planted control C2 +1).
Evidence: evidence/ and ../../GATES.md (no binaries in this folder).

## Unit 00881780 (0x00881780 + 0x00883F10, header opt-in)

This unit closes the 0x00883FD0 split, which the NEW row 0x00881C90's name_gate PASS depends on.

- HEADERS_SFX.diff: +16 / -0 lines, all inside the new opt-in `FABLE_RETAIL_CSCREENEFFECTPRIORITYSTACK_DISPLACEMENT_ENTRY_CTOR`. It
  adds the FableWin.pdb entry ctor `(const CRGBFloatColour&, long)` and the InsertDisplacementEntry declaration. No includer defines
  the macro: equiv_check over the 38-row includer closure shows 0 / 38 differing, and the planted token flags 38 / 38.
- 0x00881780: the row-local model becomes the FULL branch, written like 0x00881690. Leaf masked bytes EQUAL to HEAD's. The relocation
  respells are `_Buynode` -> STLport `_M_create_node` (0x00883F10) and `CKeySet::insert` -> `insert_unique` (0x00883FD0, the self
  there). Self unchanged.
- 0x00883F10: `CRetailList_00883f10::BuyNode` becomes the STLport `list<CDisplacementMonochromeEffectColourEntry>::_M_create_node`
  (explicit instantiation, the 0x006E4CB0 form). Raw-equal 88 bytes. The vtable relocations move to the PDB spellings.
- relabel.tsv / CATALOG.tsv: the 0x00883F10 catalog label. Strict grading of 0x00881780 needs this relabel (RELOC_NAME on the old
  label); apply it before any strict stage.
- TABLE_CHANGES: 3 deletes and 1 add (witnessed by run rows). HAND_TABLE_CHANGES: 1 rewitness (`??_ECStackEntry@@UAEPAXI@Z` ->
  0x008808E0 moves to 00880900). `apply_table --dry`: misses 0, multi-target 21 -> 21 (apply_table_dry.txt).
- EXPECTED_MOVES (written before the tracker run): 0x00883F10 and 0x00883FD0 split_unknown -> agree_std; 0x01277FF8
  split_fixable -> agree_pdb.
- T3_PULL: nf374 line 2863 (line 2870 before the wfr3 C02+C03 landing; 0x00881780 in column 2). Pull and restore; not answered.
- Slot pairs left untabled: RULINGS_NEEDED R-WM4SFX-1 (../../RULINGS_NEEDED.tsv).
- tests/: real tests for both rows. The HEAD stand-in tests are replaced.
Evidence: evidence/DISP and ../../GATES.md.
