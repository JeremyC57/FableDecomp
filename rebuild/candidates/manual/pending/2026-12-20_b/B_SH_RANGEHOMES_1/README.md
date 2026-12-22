# B_SH_RANGEHOMES_1: range destructors, list<>::erase and the map<CCharString, EGameAction> tree get their STLport names

Account B link-first kit (B4; sheets LISTERASE, RANGEDESTROY, LIGHTNINGBRANCH, VECTOR_ASSIGN_DEFS). Built with `respell_batch.py prep / build` (hand row edits; `logs/B_SH_RANGEHOMES_1.tsv`, `logs/HAND.tsv`, `logs/edits.patch`).
Built at 5de3e51e7f. Gated at bc8ee7efb0.

**Problem.** The homes of these STLport functions are landed under stand-in names (`LinkedList_Unlink_and_Free`, `_Destroy_StringRecord14`, `CRetailTree_0046ece7::Copy`, ...). Their callers bind the STLport names, so a link leaves the calls open.

**Fix.** Each home gets the name its callers bind. One shared header gets an add-only opt-in, off by default.

| Home | Is now | Evidence |
|---|---|---|
| 0x00429B02 | `list<long>::erase(iterator)` | bound by list<long>::pop_back 0x005791B5 and by CTCInventoryClothing::AddClothingToThing 0x005B43A2 |
| 0x004B7CA0 | `list<CIntelligentPointer<CThing> >::erase(iterator)` | called by `list<..>::remove` 0x0065DE8A; two landed copies are identical. The old self lacked the allocator argument |
| 0x004DBE73 | `__destroy_aux<pair<CIntelligentPointer<CThing>, long>*>` | 12-byte step, destroys the pointer through 0x00A01C10 |
| 0x00594697 | `__destroy_aux<pair<long, CDefPointer<const CContextSensitiveItemDef> >*>` | calls ~pair 0x005930F3 of this pair; called by the pair vector's destructor 0x00594BE8 and _M_clear 0x00594C10 |
| 0x006C3510 | `_Destroy<C3DSkeletalBoneMorph*>` | its only caller, vector<C3DSkeletalBoneMorph>::operator= 0x00A46790, binds this name |
| 0x006E2200 | `_Destroy<pair<unsigned long, CParticleUpdateParamDesc<unsigned long, unsigned long> >*>` | its only caller 0x006E22F0 binds this name; the old self had the value type as template argument |
| 0x004DFC27 | `__destroy_aux<CCountedPointer<CTCLightningNode::CLightningBranch>*>` | called by the vector's _M_insert_overflow 0x007F47F0; the vector is CTCLightningNode::LightningBranches (Ego_r.pdb) |
| 0x00450A3C | `__destroy_aux<CQuickAccessItemButtonGuiDef*>` | bound by 0x004532C3, 0x0046ED15 and 0x0046EE0A |
| 0x0046EBE4, 0x0046EC57, 0x0046ECE7 | `operator=`, `_M_copy`, `_M_create_node` of the tree of map<CCharString, EGameAction> | CPlayerGuiDef::GameActionValues at +0x940 (Ego_r.pdb); CPlayerGuiDef's assignment 0x0046CE2D calls 0x0046EBE4 on it |

STLport names are in no PDB set (both PDBs are Dinkumware builds).

**Callers.** The six `list<CIntelligentPointer<T> >::remove` rows 0x0065DDDB 0x0065DE48 0x0065DE8A 0x0065DF0F 0x0065DF94 0x0065E09E drop their local list, node, iterator and allocator models: each is an explicit
instantiation of `remove` in stlport/fable_containers.h (FABLE_RETAIL_STLP_LIST, FABLE_RETAIL_STLP_LIST_REMOVE_NOINLINE), so they bind the `erase` homes by their real names. The size and frame-pointer pragmas stand after the headers: before them, the headers' plain
inline functions (_List_iterator_base's constructor, _M_incr, operator!=) would be emitted as copies that differ from retail 0x0041C780, 0x0041C7A0 and 0x0041C7C0.
0x007F47F0 declares the range destructor 0x004DFC27 instead of defining its own copy. 0x004DFC27 calls `ReleaseData` 0x004D799A (FableWin.pdb) through the inline destructor; the home 0x004D799A keeps its stand-in self until its own kit.

**Shared header.** stlport/fable_containers.h: new opt-in FABLE_RETAIL_STLP_LIST_ERASE_DECL, `list::erase(iterator)` declared only. Only the six `remove` rows set it; without it nothing changes. The header's erase body would be emitted in those rows with 45 bytes against 43 in retail.

**Compiler flags (CATALOG_EDITS.tsv).** 0x0046ECE7 gets /d2inlS20, the flag of its landed sibling 0x00466255 (the same STLport member of the map<long, CCharString> tree): plain size mode leaves `_Construct` and the pair's copy constructor as calls, retail expands both.
0x0046EC57 gets the flag too. The function matches with and without it; with it the copy of `_M_create_node` in this object is identical to the home 0x0046ECE7. It also loses `#pragma optimize("y", off)`, for the same reason.

**0x00591B7F** (CTCInventory::UpdateContextSensitiveItems) loses its two `#pragma optimize("y", off)` lines. The function is unchanged. Its copy of 0x00594697 had 29 bytes against 27 in retail and is now identical to the home. The other seven
copies that differed from retail at HEAD are equal to retail now: vector<pair>::~vector 0x00594BE8, _M_insert_overflow 0x00594D36, two pair constructors 0x00592962 and 0x00592DFB, `__copy` 0x0059266B, SetDynamicCast 0x00592F12 and operator new.

**Definers of the homes outside the kit.** 20 landed copies, each compiled and compared (`logs/definers.txt`): 12 are identical. Seven copies of 0x00429B02 and one of 0x0065DE8A differ, and nothing refers to them; DIFFCOPY_OK.txt.

**Left out.**
- 0x0065B6DD (CTCVillage::RemoveVillageMember): it emits six std::find copies that differ from retail, and they would get new names. It goes with the find homes 0x0065F4E2 to 0x0065F5AA and the `__find` homes they call.

**Still open: rows that bind these homes under stand-in names.** 0x00655A2E (0x00429B02), 0x0065B6DD (0x004B7CA0), 0x004E1B08 (0x004DBE73), 0x00594BE8 and 0x00594C10 (0x00594697), 0x004E40A0 (0x004DFC27), 0x0047616E (0x00450A3C).
The insert row 0x004759AD binds 0x0046ECE7 by its new name since NE3_SELF_1 (e926a71254), which also did the sibling homes 0x00450A14 and 0x00472BDD.
At 0x004B7CA0 one table line also stays under the spelling without the traits argument (DEFINER_KEPT.tsv): 0x0071C260 and 0x0076D7B0 still define a copy of `erase` with that name.

**Link order.** These rows are not in LINK_BREAKING_OPEN; a listed home needs each of them:
- 0x007F47F0 calls 0x004DFC27 and defined its own copy of it.
- 0x00591B7F holds the differing copy of 0x00594697.
- The six `remove` rows call the `erase` homes: 0x0065DE8A calls 0x004B7CA0, the other five call the sibling homes 0x0065DDB0 0x0065DE1D 0x0065DEE4 0x0065DF69 0x0065E073, which have their names already.

**Proof that the leaves are unchanged.** `logs/leafeq.txt`: every row's leaf against its HEAD object with the renames of LEAFEQ.tsv, and the pick-any copies that differ from retail (NEQ) at HEAD and now.

**Tests.** `logs/kit_tests.log`. New test texts for 0x00429B02, 0x00450A3C, 0x004DBE73, 0x004DFC27 and 0x00594697, because the old ones modelled the old names; those of 0x00429B02 and 0x004DBE73 link with the row's object. The pass patterns are unchanged. **Moves.** EXPECTED_MOVES.tsv. 0x004D799A goes to split_fixable, not to agreement: it now has its PDB name from 0x004DFC27 and still stand-ins from 0x004DBEE7 and 0x004DA6F7.

## Landing

- Queue subject: land: B_SH_RANGEHOMES_1, eleven range-destroy, list and map-tree functions get the STLport names their callers use
- Body: 19 rows. list<>::erase, five __destroy_aux / _Destroy homes and the map<CCharString, EGameAction> tree no longer have stand-in names; two rows get /d2inlS20, and UpdateContextSensitiveItems loses a frame-pointer pragma that made eight of its copies differ from retail.
