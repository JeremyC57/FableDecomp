# runs/ab (DEF37 scope 1a): 0x005F3BCF CTCInventoryAbilities::CTCInventoryAbilities onto the shared headers -- READY pending R37-1 and R37-3

| row | self (unchanged) | grade |
|---|---|---|
| 0x005F3BCF (303 B, /Os) | `??0CTCInventoryAbilities@@QAE@AAVCThing@@@Z` (Ego_r + FableWin) | strict headers + strict leaf RELOCATION_MATCH PASS |

- **Port:** engine/CTCInventoryAbilities.h (`FABLE_RETAIL_CTCINVENTORYABILITIES` + `_MAGIC`, `_LIFETIMES_PASS23`, `_BUTTONS`, `_ONSERIALISE`,
  `_VSLOTS`, `_VSLOTS3`, `_HISCREEN` and the new `_CTOR_VSLOTS`), engine/NInventory_CTCInventoryBase.h (`FABLE_RETAIL_CTCINVENTORYBASE_VTABLE`,
  `_GLOBALUPDATE` and the new `_LIFETIMES`), NHeroInformationScreens_CBase.h (`ORIGINAL_MEMBERS_PASS22`), stlport/fable_map.h
  (`FABLE_RETAIL_STLP_MAP`, `_MAP_DTOR_DECL_ONLY`), stlport/fable_containers.h (`FABLE_RETAIL_STLP_VECTOR_FILL_NOINLINE`), engine/CVectorMap.h
  (`FABLE_RETAIL_CVECTORMAP_CTOR`). No stlport header change.
- **Departures from DEF36's HELD plan (measured):** no `y off` (VC7.1 keeps the frame by itself; with `y off` the emitted `??_G` gets a frame
  and reads NEQ the retail slot-0 body 0x005FA461, without it `??_G` is EQ, 28 bytes, and the leaf is identical); no out-of-line `~pair`
  opt-in (the implicit `~pair<long, CDefPointer<const CHeroAbilityDef> >` is already called out of line and its COMDAT is EQ 0x005F8736); no
  `MAP_CTOR_NOINLINE` (the map ctors and the vector<pair> fill ctor are explicit-specialization declarations, so their COMDATs, whose /Os
  frame-pointer bodies cannot all match in one TU, are not emitted). `vector<long>`'s fill ctor must stay visible
  (`FABLE_RETAIL_STLP_VECTOR_FILL_NOINLINE`): with `_FILL_OUTOFLINE` (declaration) the `0` moves to `[ebp-4]` (measured). The trailing
  `#pragma optimize("", on)` gives the deferred pick-any copies their owners' /O2 mode (0x00512630 91 B, 0x0050FA40 56 B); the leaf is identical
  with and without it (measured on the final row: evidence/NO_TRAILING_PRAGMA.txt; without it those two copies read NEQ, R37-3).
- **Gates (evidence/):** no compile warnings; relsym: 1 UNDEF, the vector<pair> fill ctor spelling = 0x005F9BFE's self, bound by this run's add
  line; pk_all 4 EQ (0x005F8736, 0x0050FA40, 0x00512630, 0x00CD2D0B), 0 NEQ, 86 NOADDR; ppcheck same x2; hdrcheck2 both headers default and
  every pre-existing macro =same (CTCInventoryAbilities.h 29, NInventory_CTCInventoryBase.h 52; the new `_LIFETIMES` DIFF); preprocess compare
  of 542 landed includers (rows + tests, transitive through 11 headers, + .cpp includers): 542 same.
- **vftables (vtmi.py = vtgate2.py with an MI branch: the `??_7` retail address from its reloc_bindings line; control: identical output to vtgate2
  on the SI object of 0x0066E734, evidence/VTMI_CONTROL_*):** secondary 0x01256AC0 4 slots OK; primary 0x01256AD4 86 slots, slot count = retail,
  `??_G` EQ, 76 slots OK, **10 BAD, every one a slot whose landed self / binding is a stand-in** while the object emits the PDB spelling:
  slots 9 0x005EE418 FrameUpdate (self QAE), 12 0x005F3DC6 Copy (self `PBUCTCInventoryBase`), 33 0x005FA39C OnItemSelected (self `QAEXHH`),
  35 0x0057A230 OnItemDeselected, 49 0x005BDC77 GetInventoryGuildValidity, 59 0x005BC66F ProcessButtonBReleased (bound to 4 stand-ins),
  68 0x004E7D43 ProcessTradeAction, 76 0x004E7D4D GetCategoryNameFromAssociation (self the made-up GetEmptyItemText, no PDB has it),
  83 0x005BF4ED OnItemReturnedToInventory, 85 0x005BFB01 ConfiscateItems. NAME_FIXES.tsv lists them; R37-1 asks to accept the gate with these
  and not to apply their derived slot adds (each would give the address a second spelling).
- **Overload order (slots 80 / 81):** retail 80 = 0x005BF654 `ret 14h` (the `CThing&` overload), 81 = 0x005BF32D `ret 18h` (the index one).
  `_VTABLE` alone emits them right; `_ORIGINAL_COMPLETE_METHODS_PASS22` and `_PASS22_DTOR` emit them swapped (FLAGS.tsv).
- **TABLE_CHANGES:** deletes the three made-up binder lines (`??0CLongFillVector`, `??0CHeroAbilityDefEntryVector`,
  `??0CSpellCategoryComponentMap`, witness 0x005F3BCF); adds the run's three self-spelling calls (vector<pair> fill 0x005F9BFE, map ctors
  0x005F9452 / 0x00579842; each = the target's self, no second spelling). `??1?$pair` and both `??_7` lines stay as they are.
- **EXPECTED_MOVES** (trkrun with this run's tables): 0x00512630 and 0x005F9BFE split_unknown -> agree_std, 0x005F9452 split_fixable ->
  agree_pdb. 0x00579842 stays split_fixable until runs/ie deletes `??0CAbilityComponentMap`.
- Test: the landed standalone test, unchanged (head payload). No T3 line reserves the row.
