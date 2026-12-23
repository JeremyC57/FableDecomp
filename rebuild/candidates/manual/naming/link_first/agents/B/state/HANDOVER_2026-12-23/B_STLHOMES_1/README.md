# B_STLHOMES_1: seven STLport members, ~pair and one DeleteData take their real names

Account B link-first kit (B7), from sheets STLHOMES_1, LIPSYNC_DELETEDATA, PAIR_CCHARSTRING_DTOR, DESTROY_PAIR_1 and one row of CALL_TARGETS_1. Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/B_STLHOMES_1.tsv`, `logs/HAND.tsv`, `logs/edits.patch`).
Built at __BASE__. Gated at __GATED__.

**Problem.** These rows had stand-in names (`?OnKill@T@@QAEXXZ`, `?clear@CRetailList_CountedPointer@@QAEXXZ`, `?Clear@List@@QAEXXZ`), some of them shared by several rows. Their callers bind the real names, so a link does not find these functions.

**Rows (11 renamed, 3 that emitted differing copies, 1 caller).**

| Row | Name now |
|---|---|
| 0x005356A0, 0x007A3910, 0x00593764 | `_List_base<T>::clear` of CCountedPointer<NUISystem::CAction>, CCountedPointer<CTCWillLightning::CLightningBeam>, pair<CCharString, CCharString> |
| 0x0076D7B0 | `list<CIntelligentPointer<const CThing> >::remove` |
| 0x004DBE8E | `__destroy_aux` over pair<CCharString, CTCBase::CRegisteredTCInfo> |
| 0x00787120 | `_Destroy` over CTCSkeletalMorph::CSkeletalMorph |
| 0x00591F62 | `~pair<CCharString, CCharString>` |
| 0x00592701 | the compiler's deleting destructor of that pair; was a generated stand-in name. Descriptive: no PDB lists it, its callee 0x00591F62 gives the class |
| 0x00991E10 | `CCountedPointer<CLipSyncDataBank>::DeleteData` |
| 0x005359A0 | deleting destructor of `list<CCountedPointer<NUISystem::CAction> >`. HEAD names its callee `CActionList::clear`, which is 0x00719280; retail calls 0x005356A0 at 0x005359A3 |
| 0x0053848F, 0x005384DD | names stay. `clear` is declared only (FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE): retail calls 0x005356A0 |
| 0x007A0D90 | `CTCWillLightning::GetTargets`, name stays. Its file holds `InitialiseBeams` 0x007A16F0 too. `~CLightningBeam` is declared only (retail 0x007A0770), so no copy of `clear` 0x007A3910 is left; the search takes the text of its home 0x007A3CA0 |
| 0x007A16F0 | `CTCWillLightning::InitialiseBeams`, name stays; thin row of 0x007A0D90. It called GetTargets, `CLightningBeam::Activate` 0x007A1380 and 0x008023A0 by names of local models |
| 0x008023A0 | `CTCTargetingPlayer::SetAsPickUpNewLockTarget`, was a free function over a local class |

The last three rows match as before. At HEAD each emits a pick-any copy that differs from the home and that code in its object calls.

**Names.**
- 0x005359A0, 0x0076D7B0, 0x00591F62: Ego_r.pdb and FableWin.pdb. 0x00991E10: FableWin.pdb (one PDB), and the landed 0x00992220 stores its address under this name.
- 0x008023A0: FableWin.pdb and the Ego_d carve.
- 0x0076D7B0 had the name of 0x0065DE8A, the list of CIntelligentPointer<CThing>. Its callers are members of CTCEnemy, whose lists hold CIntelligentPointer<const CThing>.
- The other five have one source, the callers (`DESCRIPTIVE.tsv`, basis one-source:caller-binding). No PDB name set lists these STLport instances.

**Form.** Explicit instantiations of the shared headers, or an emission harness that calls the implicit destructor. 0x0076D7B0 keeps its row-local STLport text and changes only the element type: the shared template would add an unused speed copy of `erase`, and its home 0x006550E2 is size code.

**Compiler-generated destructor.** The owner's four conditions (EXTRA_RULES, 2026-12-19) for 0x00591F62:
1. PDB flag: `tpi_flags.py` prints `~pair<CCharString,CCharString> void () [COMPGEN]` in Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
2. Retail bytes, read in the exe: 19 bytes, destroys `second` and jumps to ~CCharString 0x0099EAE0 for `first`. The class has no vftable.
3. Match: the row grades MATCH or RELOCATION_MATCH in the implicit form.
4. Name: the PDB spelling, which the callers bind already.

**Headers.** All add-only, off by default, no layout change.
- engine/CIntelligentPointer.h: `FABLE_RETAIL_CINTELLIGENTPOINTER_CTHING_DTOR_FORCEINLINE`, `~CIntelligentPointer<CThing>` as `FABLE_FORCEINLINE`; only 0x007A0D90 defines it. Retail expands the body there: at the end of the new-beam arm it calls `~CCountedPointer` 0x007A3200 (0x007A1343), and the two temporaries of the retarget loop call the base destructor 0x00A01C10 directly. Its base destructor 0x00A01C10 is what retail calls at all of these places; no landed row defines an out-of-line ~CIntelligentPointer<CThing>. Files without the opt-in read the same text as before.
- engine/CTCTargetingPlayer.h: `FABLE_RETAIL_CTCTARGETINGPLAYER_SETASPICKUPNEWLOCKTARGET`, the declaration, for 0x008023A0 and 0x007A16F0. With `..._SETASTARGETNEXTTHINGINDIRECTION` it gives the member at +0x40 its enum type. That part widens the condition of an existing `#if` line, so it is not add-only by the letter; without the opt-in the line reads the same.

**Home changes, strong -> pick-any.** The instantiations and one destructor. Homes: 0x004DBE8E, 0x005356A0, 0x00591F62, 0x00593764, 0x00787120, 0x007A3910, 0x00991E10, 0x00592701 (8). __OUTSIDE__

**Copies.** `logs/ALLCOPIES.txt`: the kit's objects gain 3 copies of landed homes, 2 of them IDENTICAL. The third is in `PK_DEBT.tsv`: `~CCountedPointer<NUISystem::CAction>` in 0x005356A0, unreferenced (retail expands it in this function), identical to the copy of the landed 0x00532D90.
Copies in kit rows that differ from retail's home (one.py's NEQ lines of every row), all pick-any and of the same size as at HEAD unless noted:
- 0x0053848F and 0x005384DD, called by their own code: `_List_base<CCountedPointer<CAction> >`'s constructor (27 bytes, home 0x00535140) and `list<...>::push_back` (26, home 0x00535710). Not called: `~_List_base` (23, home 0x005357E0), placement new (8, home 0x00405C10), the `_List_iterator_base` constructor (14, home 0x0041C780).
- 0x007A0D90 and 0x007A16F0: none. At HEAD 0x007A0D90 called differing copies of `~CLightningBeam` and of `GetAllThingsInRoughArea<CThingCreatureBase, ...>`; both are gone.
- 0x005356A0, not called, new: `~CCountedPointer<NUISystem::CAction>` (53, home 0x00429B72), the line above.

**Left out.** Landed objects outside the kit hold copies of three homes that differ from retail, so these homes cannot become pick-any yet: 0x0043027A `clear` of the map<CCharString, long> tree (41 bytes; 51 in 0x004304E0, 0x004317D0, 0x006768F0, 0x009D4E90), 0x00655A2E `list<long>::pop_front` (0x00AC8170, same size, other bytes), 0x004DA6C8 `~CHitLocation` (47 bytes; 53 in 0x00816AC0, 20 in 0x00818180 and 0x008181E0). With the last one go 0x004DD7EA, 0x004E1C5C and 0x00818CA0, which call or emit it. The `__destroy_aux` homes 0x005B26E9, 0x0053CC6A and 0x00440BD0: landed callers emit a copy that differs from the home and is called from code, and no spelling makes it equal so far (0x007676A0, 0x00768210; 0x0053CD69; 0x00656837).

**EXPECTED_MOVES (__NM__).** __MOVES__

**Tests.** 0x008023A0: the old test called the free function; the new one calls the member through the shared class and also checks that no other byte of the object changes. The others are the rows' landed tests, unchanged (0x00592701's holds its own copy of the function).

**Local classes.** `logs/LOCAL_MODELS.tsv` lists every class model that a row of the kit writes itself: __LOCALCOUNT__. 

## Landing

- Queue subject: land: B_STLHOMES_1, seven STLport members, ~pair and one DeleteData take their real names; InitialiseBeams calls the real GetTargets, 15 rows
- Body: 15 rows, add-only opt-ins in engine/CTCTargetingPlayer.h and engine/CIntelligentPointer.h, no order with other kits.
