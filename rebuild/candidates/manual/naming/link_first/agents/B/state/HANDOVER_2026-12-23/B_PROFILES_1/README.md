# B_PROFILES_1: the profile names of the front end and the expression event

Account B link-first kit (B4; researched by SR28). Built with `respell_batch.py prep / build` of FullDecomp (hand row edits; `logs/B_PROFILES_1.tsv`, `logs/HAND.tsv`, `logs/edits.patch`).
Built at __BASE__. Gated at __GATED__. It needs no other open kit. One shared header gets an add-only switch; three rows get another compiler flag.

## 1. What changes

**Names closed: 3, 2 of them on the original lists** (0x005955AB, 0x00593666). The third is 0x0084B010.

**Rows (6).**

| Rows | Change | Basis |
|---|---|---|
| 0x005955AB 0x00596CCE 0x00597006 0x00599D5C | NUISystem::CFrontEndManager::GetProfileNames and its callers RefreshAvailableProfiles, RefreshAvailableProfilesForDelete and DoPressStart are one unit | both PDBs list the four in ui_frontend_manager.obj |
| 0x0084B010 | the constructor of NEntityEvents::CEventExpressionPerformedTo with its real parameters, from the class's shared header; it was `void*` and a counted pointer of the row's own | FableWin.pdb; the landed 0x00846DD0 and 0x00847470 bind this name |
| 0x008954A0 | CGameScriptInterface::EntityFollowThing calls that constructor and GetDef<CExpressionDef> 0x00593666 under their real names | both PDBs for the row |

**The unit.** The source of 0x00596CCE holds the four functions in retail's order; 0x005955AB, 0x00597006 and 0x00599D5C are thin rows of it (OPTION_S.tsv). The body stands in 0x00596CCE.

- Why: at HEAD the home is strong, and 0x00596CCE and 0x00597006 each carry a second copy of it from a switch of engine/CFrontEndManager.h (525 bytes, retail has 556), which their own calls use. A declaration alone does not work for 0x00599D5C: 228 bytes, retail has 227.
- FABLE_RETAIL_CFRONTENDMANAGER_GETPROFILENAMES_BODY stays in the header, because CFrontEndManager::Update 0x00599E3F still uses it.

**Compiler flags (CATALOG_EDITS.tsv).** /GS is added to the three callers. One object has one set of flags.

| Row | Flags at HEAD | Flags now | Bytes at HEAD | Bytes now | Retail |
|---|---|---|---|---|---|
| 0x005955AB | /O2 /Oy /W3 /GS | no change | 556 | 556 | 556 |
| 0x00596CCE | /O2 /Oy /W3 | /O2 /Oy /W3 /GS | 824 | 824 | 824 |
| 0x00597006 | /O2 /Oy /W3 | /O2 /Oy /W3 /GS | 546 | 546 | 546 |
| 0x00599D5C | /O2 /Oy /W3 | /O2 /Oy /W3 /GS | 227 | 227 | 227 |

The retail bytes that show /GS for the object: 0x005955AB reads the cookie 0x0139C8A8 at its entry and calls `__security_check_cookie` 0x00BFE9F9 at its end. The three callers have no buffer, so VC7.1 gives them no cookie with the flag, and retail has none there. The two Refresh functions stand between `#pragma optimize("y", off)` and `("y", on)`, because retail has a frame pointer in them.

**One home goes from strong to pick-any (HOME_CHANGE.tsv): 0x0084B010.** Two source files need the body. 0x008954A0 has its 274 bytes only with the constructor's body in sight; with a declaration it has 286. In all three builds it is in game_script_interface_actions.obj, while the constructor is in creature_action.obj. No inline place was found: the four callers call it.

**Header.** engine/NEntityEvents_CEventExpressionPerformedTo.h gets FABLE_RETAIL_CEVENTEXPRESSIONPERFORMEDTO_GETLIFETIME_DECL, which declares GetLifeTime, slot 3, 0x00810EE0. Users: 0x0084B010 and 0x008954A0. No other row sees a change.

**Helper in 0x0084B010.** `MakeOne`, in an anonymous namespace, builds one object, so that the compiler emits the constructor there. It is marked as scaffolding and is never called.

## 2. Copies, tests, checks

**No copy differs from its home.** At HEAD 0x00596CCE and 0x00597006 each use six copies whose bytes are not retail's (retail has none of the six forms under these names, `inretail.py`). All are cured; the unit's own four functions keep retail's bytes.

| Home | Copy at HEAD / now / home | Cure |
|---|---|---|
| 0x00412130 ~vector<CWideString> | 30 / 49 / 49 | body in the unit, see below |
| 0x00412330 vector<CWideString>::_M_insert_overflow | 181 / 280 / 280 | the same |
| 0x00412450 vector<CWideString>::erase(first, last) | 52 / 104 / 104 | the same |
| 0x004128A0 vector<CWideString>::push_back | 56 / 59 / 59 | the same |
| 0x0040E290 std::__copy over CWideString | 46 / 53 / 53 | the same |
| 0x0040DD60 std::__uninitialized_copy over CWideString | - / 46 / 46 | the same |
| 0x0059B5D7 map<FRONTEND_SCREEN, CComponent*>::operator[] | 78 / 69 / 69 | the header's own switches FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE and _BOUNDS_BODY_PASS22 |
| 0x0040EC50 CWideString's scalar deleting destructor | 31 / none | std::_Destroy names the destructor |

**The bodies in the unit** (A's five conditions for a specialization with a body in a row). The unit is size code; the homes of the vector's members are speed code. VC7.1 compiles a template member in the setting that holds at the end of the unit, so the shared bodies give size code here. 0x00596CCE writes seven of them out as `template<> inline`, between `#pragma optimize("", on)` and `("s", on)`.

1. Each is `inline`, so the copy is pick-any.
2. The bodies are those of stlport/fable_containers.h, with the same callees. Two lines of _M_insert_overflow are joined.
3. Each copy with a home is byte for byte the home's (table above).
4. They are marked "Fidelity: scaffolding, not retail". Forms that failed: declarations alone (the unit then has 838, 540 and 228 bytes; retail 824, 546 and 227), and `#pragma optimize("", on)` at the end of the unit (822 and 544 bytes, and other copies then differ).
5. This paragraph names them: _Destroy, __copy, __uninitialized_copy, ~vector, _M_insert_overflow, push_back and erase(first, last), all for CWideString. All homes are landed.

**Helpers without a home (NOHOME_BOOK.tsv, 2 lines).** The deleting destructor and the destructor of CEventExpressionPerformedTo are booked at 0x0084B670 and 0x0084B690 and equal retail there; those two rows are landed under private names.

**Models that stay in a row.** None: `local_models.py` finds no class model in the staged row sources.

**Tests.** The landed tests of all 6 rows pass; none changes. `logs/kit_tests.log`.

**Class tables.** 0x0084B010 and 0x008954A0 write class tables. The check of gate step 6 (`vtgate2.py`, `vtbetter.py`) passed for both before the build.

**Call targets.** Every call and data reference of the 6 functions was compared with retail before the build: 156 references, no wrong target.

**Proof that the leaves are unchanged.** `logs/leafeq.txt`.

**Moves.** EXPECTED_MOVES.tsv.

## Landing

- Queue subject: land: B_PROFILES_1, the front end's profile functions are one unit and the expression event has its real constructor
- Body: 6 rows, 3 names closed. GetProfileNames 0x005955AB and its three callers stand in one source with /GS, as retail's object has them. CEventExpressionPerformedTo's constructor 0x0084B010 comes from the class's header.
- For A: 0x0084B670 and 0x0084B690 can take their real names, `??_GCEventExpressionPerformedTo@NEntityEvents@@UAEPAXI@Z` and `??1CEventExpressionPerformedTo@NEntityEvents@@UAE@XZ`.
