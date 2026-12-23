# B_SHAPES_1: the shape manager, the emitter thing and their callers use the real classes

Account B link-first kit (B4). Built with `respell_batch.py prep / build` of FullDecomp (hand row edits; `logs/B_SHAPES_1.tsv`, `logs/HAND.tsv`, `logs/edits.patch`).
Built at __BASE__. Gated at __GATED__. It needs no other open kit. Two shared headers get add-only opt-ins, off by default. One row changes its compiler flags to /Gr (0x0082FB90, below).

Homes: 0x007640F0, 0x00764BC0, 0x00755F40, 0x00789238 (strong at HEAD, pick-any here).

No landed object outside the kit holds a copy under one of these names that differs from its home (outdiff, old and new names).

## 1. What changes

**Problem.** Each of these functions is right in its own row, but a caller or the row itself wrote the class out by hand, so one function had two names. The rows now take the classes from the shared headers.

**Names closed: 17, 9 of them on the original list** (0x006E2640, 0x00755F40, 0x007624E0, 0x007640F0, 0x00764BC0, 0x00765210, 0x00789238, 0x0082F930, 0x008E3240). The others are 0x00453554, 0x006E11F0, 0x006E2710, 0x00762580, 0x00764D10, 0x0082F0D0 and the data 0x01380104 and 0x013B8A1C. Every landed row binds one spelling, and no landed object uses a copy under it that differs from the home.

| Group | Homes |
|---|---|
| CTCShapeManager | 0x007624E0 GetInstantiationFromEnum, 0x007640F0 std::__find over the list of all managers, 0x00765210 _M_insert_overflow of the same vector |
| NShape::CSubdivisionTriangle | 0x00764BC0 std::__copy over its counted pointers |
| CTCDParticleEmitter | 0x006E2640 the constructor of CParticleCreationParameters (called by 0x006E11F0 Create) |
| CHitParameters | 0x00789238 the constructor with nine arguments |
| CPersistTraits | 0x00755F40 TransferIn of pair<long, long>, called by 0x00756D00 |
| CDefClassBase | 0x008E3240 GetSubDef<CThunderBattleDef>, called by 0x0096C2E0 |
| Scripted map brush | 0x0082F930 insert_unique with a hint, of map<unsigned __int64, CThingPosAndOrientation> |

**Rows (19).** 0x007624E0 0x00761200 0x00761F40 0x00762E10 0x007640F0 0x00762090 0x00762110 0x00764BC0 0x007634E0 0x00763060 0x00755F40 0x00789238 0x0078D250 0x00854DD0 0x0096C2E0 0x006E11F0 0x0082FB90 0x00756D00 0x00B12EF0

**Names of the rows' own functions.** SELF_SYMBOLS.tsv lists the new ones; the old ones are in `logs/HAND.tsv`. The points to look at:

- 0x006E11F0 is the static member CTCDParticleEmitter::Create (HEAD: a free function over classes of its own).
- 0x007640F0 takes the element type CTCShapeManager* from its only caller, the landed destructor 0x00762110, which searches CTCShapeManager::RegisteredInstantiations.
- 0x01380104 is bound as g_IdentityRHSet, the spelling of the landed 0x006E13E0.
- The rows 0x00762090 and 0x00762110 bind the vector at 0x013BAD80 as the static member RegisteredInstantiations (Ego_d).

**Headers.**

| Header | Opt-in | Users |
|---|---|---|
| engine/CTCShapeManager.h | FABLE_RETAIL_CTCSHAPEMANAGER_CTOR: declares the constructor, the destructor and two overrides of the class table | 0x00762090, 0x00762110 |
| the same | FABLE_RETAIL_CTCSHAPEMANAGER_REGISTEREDINSTANTIATIONS: declares the static vector | 0x00762090, 0x00762110 |
| engine/NShape_STLHelpers.h | FABLE_RETAIL_NSHAPE_COPY_PICKANY: the same body of __copy as a pick-any copy | 0x007634E0, 0x00763060 |

**Compiler flags.** 0x0082FB90 (CScriptedMapBrush's operator[] of the map): /O2 /Oy /W3 becomes /O2 /Oy /W3 /Gr. Retail passes the iterator pair of 0x0082F930 through ecx and edx, and the row's own STLport helpers are __fastcall without a keyword in the shared header. The function itself stays RELOCATION_MATCH.

**Template member: 0x00755F40.** TransferIn is a member of the class template CPersistTraits<std::pair<T1, T2> >, so its home is pick-any, as its equal copy in the caller 0x00756D00 is. The row has the partial specialization of that caller in place of a full one. Template instances need no line in HOME_CHANGE.tsv.

**Home change (HOME_CHANGE.tsv): 0x00789238.** The nine-argument constructor of CHitParameters is a function of the shared header, so it turns pick-any. Fable.exe has it inline nowhere; the evidence is the object file. All three PDBs take it from tc_trap.obj, which has nothing to do with the class, and its other three constructors from tc_will_lightning.obj, combat_action_stealth.obj and tc_entity_events.obj, three more unrelated objects. Each is the first object that uses its constructor. The landed copies in other rows are IDENTICAL to the home (new-self check).

**Emit helper.** 0x00789238 is the inline constructor body of engine/CHitParameters.h. A helper in an anonymous namespace makes the compiler write it out (scaffolding, marked).

**Thin rows.** 0x00761200, 0x00761F40 and 0x00762E10 include the source of 0x007624E0: one unit, as in retail.

**Two specializations in a row: 0x0082FB90.** _Rb_global<bool>::_M_decrement and the map tree's insert_unique.

1. Both are inline, so pick-any.
2. The bodies are those of stlport/fable_map.h with the types filled in.
3. The copies are IDENTICAL to the landed homes 0x004294E2 and 0x0082F860 (comdat_cmp).
4. They are marked as scaffolding, not retail, in the row.
5. The forms that failed: extern template of the two (192 bytes, another store order), FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY (off under the define that the row needs), a header instance (one row only).

## 2. Copies, tests, checks

**Copies that differ from a home that the kit does not change (NEQ).** None of these homes changes its kind or its name here.

| Row | Copy | Home | State |
|---|---|---|---|
| 0x0096C2E0 | CDefPointer<CDefClassBase>'s destructor and Release | 0x0048550C, 0x00485033 | unused, new; byte for byte the copies of the landed row 0x007677E0 (PK_DEBT.tsv) |
| 0x0096C2E0 | CThingSearchTools::GetPFirstThing<CThingFilter_HasScriptName, CThing> | 0x0056D050 | used, at HEAD, byte for byte |
| 0x0078D250, 0x00854DD0 | _M_erase, clear and the destructor of the damage map's tree | 0x00450903, 0x0045128D, 0x00451AC6 | unused, at HEAD |
| 0x0078D250 | C2DBoxI's constructor, CThing::GetTC<CTCCreatureModeManager> | 0x00434740, 0x005CC447 | unused, at HEAD |
| 0x00756D00 | map<CCharString, pair<long, long> >::clear | 0x007560C0 | unused, at HEAD |
| 0x00756D00 | CPersistTraits<pair<long, long> >::TransferOut | 0x00755A30 | used, at HEAD |

Every differing copy was compared with HEAD's byte for byte and by relocation.

**Helper without a home (NOHOME_BOOK.tsv, 1 line).** The deleting destructor of CBasicShape, slot 0 of its class table, is reached in 0x007624E0 and 0x00762E10. It equals retail at 0x00765B10, a row landed under a private name.

**Models that stay in a row.** Every class model that `local_models.py` finds in the staged row sources. All are at HEAD.

| Models | Rows |
|---|---|
| CBasicString, CCharString, CStringParser, pair | 0x00755F40 0x00756D00 |
| CCharStringData, CCursorPos, CPersistContext, CPersistTraits, CPersistTraitsSLONG, CStringParserCommentBoundaries, _Nonconst_traits, _Rb_tree, _Rb_tree_base, _Rb_tree_base_iterator, _Rb_tree_iterator, _Rb_tree_node, _Rb_tree_node_base, _STLP_alloc_proxy, _Select1st, allocator, binary_function, less, list, map | 0x00756D00 |
| CTrack | 0x007624E0 |
| C3DAngles, CScriptedMapBrush, CThingPosAndOrientation | 0x0082FB90 |
| CTCCoopSpirit | 0x00854DD0 |
| CAIBrain, CAIStateGroupBase, CAIStateGroup_Thunder, CIntelligentPointerCreature, CIntelligentPointerThing, CTCEnvironmentValue, CTCTargeting, CThing, CThingFilter_HasScriptName, CThingSearchTools | 0x0096C2E0 |
| CCardinalSpline, CPSCBase_00b12ef0, CPSCEmitterGeneric, CParticleUpdateParamDesc | 0x00B12EF0 |

**Tests.** The test of 0x0078D250 gets one more stub: the row's object now only declares the damage map's constructor (0x00453554). All other tests stay. `logs/kit_tests.log`.

**Class tables.** Twelve rows have a class table. The check of gate step 6 (`vtgate2.py`, `vtbetter.py`) passed for each before the build.

**Call targets.** Every call and data reference of the 19 functions was compared with retail before the build: 379 references, no wrong target.

**Proof that the leaves are unchanged.** `logs/leafeq.txt`.

**Moves.** EXPECTED_MOVES.tsv.

## Landing

- Queue subject: land: B_SHAPES_1, the shape manager, the emitter thing and their callers use the real classes
- Body: 19 rows. CTCShapeManager's functions form one unit and use the shared vectors and counted pointers, CTCDParticleEmitter::Create and the nine-argument constructor of CHitParameters use the shared classes, so 17 functions and data have one spelling.
