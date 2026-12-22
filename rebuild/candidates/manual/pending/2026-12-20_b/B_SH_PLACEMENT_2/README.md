# B_SH_PLACEMENT_2: the map<long, CCharString> and map<int, CCharString> trees apart, map<CCharString, long> and the screen filter vector under their names

Account B link-first kit (B4, sheet PLACEMENT_2). Built with a private copy of `respell_batch.py prep / build` (hand row edits; `logs/B_SH_PLACEMENT_2.tsv`, `logs/HAND.tsv`, `logs/edits.patch`; see "The name that changes owner").
Built at 209c97e642. Gated at 7b3722b940.

**Problem.** Two trees of the same shape share one name. The tree of RunCutsceneMacro (0x00CD22C0, 0x00CD29F0, 0x00CD2DDC, 0x00CD3211) is a map<int, CCharString>, but its rows are named for `long`. The real map<long, CCharString>
tree (0x004509D9, 0x00451B4B, 0x00453607) has made-up names. The find of map<CCharString, long> (0x0042BEF2) and the destructor of vector<CScreenFilterSThingByPass> (0x00CD3C8B, 0x00CD3625) have made-up names too, and callers of its operator[] (0x00519230) use made-up ones.
A link ties these calls to the wrong tree, or to nothing.

**Fix.** Each home gets its STLport or PDB name, and every caller below uses it. No header edit.

| Row | Is now | Evidence |
|---|---|---|
| 0x00451B4B | `_Rb_tree<long, ...>::_M_erase` | called for IDToProfileName by 0x009F9020 and for CutSceneEvents by 0x00693EF0, both map<long, CCharString> (Ego_r.pdb) |
| 0x00453607 | `_Rb_tree<long, ...>::clear` | calls 0x00451B4B; the landed 0x00466152, operator= of this tree, emits an IDENTICAL copy |
| 0x004509D9 | `??_G` of pair<const long, CCharString> | called with 0 by 0x00451B4B |
| 0x00CD22C0, 0x00CD29F0, 0x00CD2DDC, 0x00CD3211 | the same functions of the `int` tree | callees of RunCutsceneMacro 0x00CBFB7D, whose own copies carry the `int` names |
| 0x0042BEF2 | `map<CCharString, long>::find() const` | calls the tree's `_M_find` 0x0042B467 and returns the iterator |
| 0x00CD3C8B | `~vector<CScreenFilterSThingByPass>` | Ego_r.pdb and FableWin.pdb; 0x00CBFB7D binds it here |
| 0x00CD3625 | `__destroy_aux<CScreenFilterSThingByPass*>` | called by 0x00CD3C8B; 16-byte step, ~CScriptThing 0x004AA840 per element |
| 0x00666850 | `CThingCreatureBase::GetPhonemeAnim` | Ego_r.pdb and FableWin.pdb; slot 71 of the CThingPlayerCreature vtable; reads CCreatureDef::PhonemeAnim |

Callers: 0x009F9020, 0x00693EF0, 0x0062EBC0, 0x005BEB57, 0x0098A9A0, 0x009D4F90, 0x009D4F10 and 0x00CBFB7D.

**The deleting destructors 0x004509D9 and 0x00CD22C0 go from written functions to the compiler's own.** The owner's four conditions (EXTRA_RULES, 2026-12-19), for both:
1. PDB flag: `tpi_flags.py` prints `~pair<long const ,CCharString> void () [COMPGEN]` and `~pair<int const ,CCharString> void () [COMPGEN]`, each with `__vecDelDtor void* (uint) [COMPGEN]`, in Ego_r.pdb and in FableWin.pdb.
2. Retail bytes: neither function stores a vftable.
3. Match: both are RELOCATION_MATCH, and steps 5 and 6b are clean.
4. Name: the pair is the value type of the tree whose `_M_erase` calls the function. The pair records are in both PDBs.
Both use the emission harness of the landed 0x004DBE39. 0x00CD3625 calls ~CScreenFilterSThingByPass, which is `[COMPGEN]` in both PDBs too; retail and the row have it inline, as ~CScriptThing.

**The name that changes owner.** `_M_erase` of the `long` tree was the name of 0x00CD29F0 and is now the name of 0x00451B4B. `respell_batch.py` refuses a name that is still bound elsewhere, and reads only HEAD's table for that. The private copy
allows it when every row that binds the name at the old address gives it up in the same build, and stops if one of those rows does not prove. TABLE_CHANGES.tsv holds the result; no name of this kit has two targets.
The binding of the `long` `??_G` at 0x00CD22C0 is deleted: 0x00CD29F0 was its only caller there. The landed 0x00466152 still defines a copy of that function, and comdat_cmp finds it IDENTICAL to the one 0x00451B4B emits.

**Catalog names.** MANIFEST_RELABEL.tsv gives the ten rows whose catalog name was wrong (`LTextTreeWalkThrough::BuildTreeArray`, `ScalarDeletingDtor_004509d9`, ...) the name of their new self.

**Row-local models.** 0x00693EF0 and 0x009F9020 keep local tree models. Their `clear` and destructor text sits in a local map wrapper, because retail expands it there: a member of `std::_Rb_tree` would leave a speed copy of 0x00453607 or 0x004302CD
in these objects, which differs from the home.

**Copies of the homes.** `logs/copies.txt`: the copies in the kit's own objects. `logs/emitters.txt`: the landed definers outside the kit. Of the landed definers outside the kit, eleven hold a differing copy of 0x0042BEF2, and the others are identical.
0x00CBFB7D gets two edits: FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY (an existing opt-in) and the destructor of vector<CScreenFilterSThingByPass> declared only. Its differing copies of 0x00CD29F0 and 0x00CD3C8B are gone.
DIFFCOPY_OK.txt says why the copies of 0x0042BEF2 do no harm.

0x00666850 moves to the shared headers. It keeps HEAD's stand-in body of `CDefClassBase::GetSubDef<CCreatureDef>` (0x00485815), which is strong. The shared header's body would be a pick-any copy, and 24 other landed rows define this template strongly
too, so the two would clash at link. The copy is debt from HEAD; the kit does not change it.

**Left out.** From the sheet:
- 0x00401490, 0x0042B144, 0x0042B636, 0x0042B677 and 0x00821A80: 0x0041E6D3, which account A holds, has differing copies of these homes.
- 0x00401400, 0x0121A7CA, 0x0121F86F and 0x01228ED8: the size rows emit the `vector destructor iterator` helper in 42 bytes, retail has 49, and no setting found so far changes that.
- 0x00519230, `map<CCharString, long>::operator[]`: matched under its name, but 0x00CBFB7D calls its own 100-byte copy (retail 118), and step 6b stops on that. FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY would remove the copy, but it changes
  RunCutsceneMacro itself. The fix is a speed-mode body for `operator[]`, a new opt-in in stlport/fable_map.h, in a later kit. The home keeps its present self, which lacks the allocator argument. Its callers 0x009D4F90 and 0x009D4F10
  take the full name here, which 0x00CBFB7D binds at 0x00519230 already.
- 0x004FF900 (`CWorldMap::RegisterScriptedMapBrush`, both PDBs) and its caller 0x00820F80: both match, but 0x004FF900 may not keep local models of the two classes. It needs two new
  declaration-only opt-ins: `void RegisterScriptedMapBrush(long, const CScriptedMapBrush&)`, public, in engine/CWorldMap.h, and `const CCharString& GetName() const` in engine/CScriptedMapBrush.h. 0x00820F80 needs none of its own; it binds the
  new name of 0x004FF900. Both go to a later kit.

- `CDefClassBase::GetSubDef<CCreatureDef>` (0x00485815) stays strong in 25 landed rows, each with a non-inline explicit specialization of its own (read from the sources): 0x005B36E9 0x005CD33F 0x005F4A86 0x0061A6A0 0x00665E90 0x00666850
  0x00667D30 0x006AEBF0 0x006AEEA0 0x006E2C00 0x006E3780 0x007079E0 0x00729410 0x007294A0 0x00757B30 0x00757C90 0x008077B0 0x00811190 0x00811470 0x008115A0 0x008648A0 0x00864B30 0x008B7350 0x00962C10 0x00963640. A kit of its own takes them.

**Still open.** 0x009F9A50 binds 0x00451B4B as `CTCCarryable::Detach_00451b4b`, and 0x004543AF binds 0x00453607 under a helper name; 0x004543AF belongs to another group.

**Link order.** These rows are not in LINK_BREAKING_OPEN; a listed row needs each of them:
- 0x00CD29F0 holds the name that the listed 0x00451B4B must get. 0x00CD2DDC and 0x00CD3211 (listed) call it and each other.
- 0x005BEB57, 0x0062EBC0, 0x00666850, 0x0098A9A0, 0x009D4F10 and 0x009D4F90 call listed homes under made-up names, or hold a differing copy of one (0x0062EBC0).

**Proof that the leaves are unchanged.** `logs/leafeq.txt`: every row's leaf against its HEAD object with the renames of LEAFEQ.tsv, and the pick-any copies that differ from retail (NEQ) at HEAD and now.

**Tests.** `logs/kit_tests.log`. New test texts for 0x00451B4B, 0x00453607, 0x00666850, 0x00CD3625 and 0x00CD3C8B, because the old ones modelled the old names; 0x00CD3625's links with the row's object. The pass patterns are unchanged. **Moves.** EXPECTED_MOVES.tsv.

## Landing

- Queue subject: land: B_SH_PLACEMENT_2, two trees that shared one name get their own, and their callers with them
- Body: 19 rows. map<long, CCharString> and map<int, CCharString> no longer share names; map<CCharString, long>, the screen filter vector and GetPhonemeAnim get their STLport or PDB names.
