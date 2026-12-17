# Kit P4B_R18C (respell_batch.py): C6 `__uninitialized_copy<>()`, 5 rows: two caller binders, one `hdr` copy, CCountedPointer<CEngineSimulationBase> copy + its insert-overflow owner

Agent B, PLAN5 round 19 (brief work order item 1). Unit C6_unknown_std_mixed (assign/b, group `__uninitialized_copy<>()`; 0x00B83C30 also
C11_unknown_placeholders). Generators: r19/gen19.py (kind `hdr`), r18/gen18.py (kind `ccp`); hand edits r19/c/ed19c.py; build r19/c/build19c.sh.

## Rows
- **Caller binders (self already right):** the caller's local stand-in declaration of the callee becomes the STLport 4.6 template
  declaration in namespace std (`__fastcall`, `const __true_type&`), called with pointer casts; object-equal under the rename map.
  - 0x0045BCF2 `CActiveFile_AllocateAndCopy` -> 0x0045BCC1 `std::__uninitialized_copy<const unsigned long*, unsigned long*>` (was
    `?CActiveFile_CopyRange@@YIPAXHHPAXPBX@Z`; landed 0x0045BC09 binds the same std spelling).
  - 0x00462F50 `AllocateType_char_462f50` -> 0x00462F1F `std::__uninitialized_copy<const bool*, bool*>` (was `?fable_init_462f50@@...`;
    landed 0x00462E78 binds the same). Its test now supplies the callee as an explicit specialization (same checks). Its source gains
    `// Leaf: _AllocateType_char_462f50@12` (strict-leaf grading took the catalog name, which is not its symbol).
- **`hdr` kind:** 0x008B24F0 `std::__uninitialized_copy<CCombatAction*, CCombatAction*>`: explicit instantiation of fable_containers.h over
  engine/CCombatAction.h (byte-equal; caller 0x008B3350 binds it).
- **`ccp` kind + owner:** 0x00B82DF0 `std::__uninitialized_copy<CCountedPointer<CEngineSimulationBase>*, ...>` (gen18 `ccp`), and its caller
  0x00B83C30 `vector<CCountedPointer<CEngineSimulationBase> >::_M_insert_overflow`: the placeholder pointee `CUnprovenPointee_00b83c30`
  becomes `CEngineSimulationBase` (its only caller 0x00B83E70 is proven: Ego_r.pdb CEnginePrimitiveSimulationInfo::Simulations,
  CArray<CCountedPointer<CEngineSimulationBase> >, and binds this body with that element). Self respell plus its binders of 0x00B82DF0,
  0x00B82860 (`__uninitialized_fill_n`) and 0x00B83580 (`__destroy_aux`); the same-TU inline COMDATs (_M_clear, allocate, the
  CCountedPointer copy ctor / dtor, ...) are map-only HAND lines. Its test comment loses the placeholder name. The placeholder identifier
  leaves the source (SOURCE_PLACEHOLDERS line of this file closes).
- Catalog: CATALOG_EDITS `Module` -> `std` (0x008B24F0, 0x00B82DF0); ORACLE_EDITS `name` lines for the same two. DECISIONS.tsv basis `std`.
- RESIDUAL_OK: `?Uninit_copy@@YIPAUElem@@PAU1@00UTag@@@Z`: the text hits are the "Was the generated stand-in" comment lines of the
  landed P4B_R18B rows (each binds its own std name); kept table line, as R18B.

## Tracker moves: EXPECTED_MOVES.tsv
5 split_unknown -> agree_std: 0x0045BCC1, 0x00462F1F, 0x008B24F0, 0x00B82DF0, 0x00B83C30.

## LEFT (no T3 line)
- 0x008B2580 (`CCombatAction const*`) and 0x00A11210 (`CPlane*`): byte-equal as rows, but gate step 6b: the landed callers 0x008B3180 /
  0x00A13650 define their own same-name pick-any copy and comdat_cmp finds it DIFFERENT. Needs the caller TU fixed (an Option S thin row
  of the caller unit, or the caller taking the fable_containers.h body) first.
- 0x005654B0: its two callers 0x00568D40 (shared row: agent C's B6c classmove, Codex C10) and 0x00566CD0 must both respell; left to the
  0x00568D40 owner's kit.
- Caller-binder rows whose caller DEFINES the callee in its own TU (non-template noinline or local-namespace template over a local Element):
  0x006D3770 (0x006D4750), 0x006FB1C0 (0x006FC130), 0x0085DB50 (0x0085E570), 0x0086D530 (0x0086E4B0), 0x009CA190 (0x009CAD20),
  0x009E11A0 (0x009E1750), 0x009EE0A0 (0x009EFA50), 0x00AD1990 (0x00AD54F0), 0x00A95820 (0x00A97F70): a declaration respell cannot
  prove object-equal; each needs the caller's element model and its own self respelt (caller-unit kit).
- The callers' own stand-in selves (0x0045BCF2, 0x00462F50) and 0x00B83580 / 0x00B82860 selves stay as they are.
- Stale comment: 0x00B83E70's Identity line still says 0x00B82DF0 is bound only with CUnprovenPointee_00b83c30 (no sweep while kits are pending).

## Gate
Gated at 65164e7d8c (`$S/gate_slot.sh bash gate19.sh P4B_R18C OUT`): `KIT_P4B_R18C_GATES_PASS` (669 s; log `logs/gate.log`).
- Step 4: 5 rows MATCH / RELOCATION_MATCH with PASS (strict headers + strict leaf); LEAFEQ PASS 4 rows, 0x00B83C30 objeq with the HAND map.
- Step 5: pk_all EQ 7, NOADDR 18, NEQ 0 (no-home pick-any copies listed in `logs/NOHOME_gained.txt`).
- Step 6b: 3 new selves; the landed definers' copies (0x008B3350, 0x00B83E70) are identical pick-any copies; 0 T3 debt.
- Step 8: moves 5 = EXPECTED_MOVES 5. No T3 lines.
- First round (same day) stopped at 6b on 0x008B2580 / 0x00A11210 (see LEFT); they were taken out and the kit rebuilt.

## Landing
- **Queue subject:** `land: C6 __uninitialized_copy: two caller binders onto the STLport template, CCombatAction copy on fable_containers.h, CCountedPointer<CEngineSimulationBase> copy and its _M_insert_overflow lose the placeholder pointee, 5 tracker moves (PLAN5 kit P4B_R18C)`
- **Body:** `0x0045BCF2 / 0x00462F50 declare their callee as std::__uninitialized_copy<const T*, T*>(..., const __true_type&) like landed 0x0045BC09 / 0x00462E78 (object-equal). 0x008B24F0 and 0x00B82DF0 become fable_containers.h instantiations over CCombatAction / CCountedPointer<CEngineSimulationBase>. 0x00B83C30's element is CCountedPointer<CEngineSimulationBase>, the proven element of its only caller 0x00B83E70.`
