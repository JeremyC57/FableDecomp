# C_LAST_1: 15 rows, the last single names of the original lists take their real names

Account C link-first kit, built from account B's hand-over (HANDOVER_2026-12-23, kit B_LAST_1, 16 rows; 0x006D41F0 is left out, see "Open work"). It needs no other open kit. Two shared headers get one add-only opt-in each.

## What changes

| Rows | Change | Basis |
|---|---|---|
| 0x00A787D0 | calls `insert_unique` 0x00A819B0 under its real name; the class comes from engine/CNavNavigableLeafNode.h | both PDBs for the row; the STLport instance as the landed 0x00A789F0 calls it |
| 0x00C46C40 0x00C46C60 0x00C46C80 0x00C46CA0 | the key of the comparator group is SRegionLookupKey, as its operators 0x00C466B0 and 0x00C466C0 have it. The two key comparators get the key type in their own names | descriptive (libpk has no PDB and no RTTI) |
| 0x00C5C130 | `sal_levelToGain`, a thin row of 0x00C5CA60 now: a file static has no home outside its file | one source, GameCODA SDK 2.10 (SalSw2DVoice.obj); descriptive line |
| 0x00C449A0 | ``CCoda2DSource::`scalar deleting destructor'`` (was `CLandscapeBackgroundPatch_vector_deleting_destructor`, a stand-in class with a cast) | descriptive line, see below |
| 0x00B88ED0 | calls `CDisplayManager::CopyBackBufferToTexture` 0x009BF5E0 with its real return type, CTexture& | both PDBs |
| 0x00BD91C0 0x00BD9200 | constructor and destructor of `CEngineInternalPrimitiveAnimatedMesh::CCache`, the class around one map | one PDB (FableWin) for the names, both PDBs for the flag, see below |
| 0x0090F110 | calls `CBaseIntelligentPointer::GetPItem` 0x00A01B50 with its real return type, through `CIntelligentPointer<CThing>::Get()` of the shared header | both PDBs. The name closes only with 0x00699090 as well |
| 0x00A3F470 | calls `CCharString::~CCharString()` 0x0099EAE0. Its own name stays (no PDB has this pair instance) | both PDBs |
| 0x00B6B700 0x00B6BAB0 | `std::__uninitialized_fill_n` and `std::__uninitialized_copy` for CVertexShader, explicit instances of the shared STLport templates | the names that the landed callers 0x00B6C120 and 0x00B6C5D0 bind |
| 0x00B5A0D0 | the class takes its missing virtual functions in slot order, so that the row stores the class tables with retail's three slots | the slot 1 name GetDebugName (0x00987CF0), landed with C_COMP_1 |

**0x00C449A0, a deleting destructor that nothing refers to.** The function (30 bytes) calls ~CCoda2DSource 0x00C3D0D0 and frees through CodaFree 0x00C3C370. The compiler makes this one-object form (`??_G`) with the vftable of the class, 0x012B7B88. Slot 0 of the vftable holds the array form (`??_E`, 0x00C3D8B0) instead, because CCodaContext::Create 0x00C3DFD0 has `new CCoda2DSource[n]`. So the one-object form stays in the program without a call or a table that points to it. The row stands on engine/CCoda2DSource.h now and has no code of its own; the nine vftable slots of its object stand in the order of Fable.exe. The name is descriptive: no PDB covers GameCODA, basis as for 0x00C3D8B0. engine/CCoda2DSource.h gets the opt-in FABLE_RETAIL_CCODA2DSOURCE_ALLOCATEVOICE: slot 8 is pure in the base class, and the 2D source has 0x00C448A0 there, which is no row yet.

**0x00BD91C0 and 0x00BD9200** (owner's rule of 2026-12-19, four conditions):

| Condition | 0x00BD91C0 `CCache()` | 0x00BD9200 `~CCache()` |
|---|---|---|
| PDB flag | method attributes 0x103 (compiler-generated) in the class records of Ego_r.pdb and FableWin.pdb | the same |
| Retail bytes | the class has one member, a map; the body is that map's: a new header node | `_M_erase` of the map, then the header node goes to the free list |
| Match | relocation match, 54 bytes | relocation match, 66 bytes |
| Name | FableWin.pdb has `??0CCache@CEngineInternalPrimitiveAnimatedMesh@@QAE@XZ` | FableWin.pdb has `??1CCache@CEngineInternalPrimitiveAnimatedMesh@@QAE@XZ` |

The rule names destructors and copy constructors. So the destructor is left to the compiler and the constructor's empty body is written out, behind the opt-in FABLE_RETAIL_CENGINEINTERNALPRIMITIVEANIMATEDMESH_CCACHE_CTOR of engine/CEngineInternalPrimitiveAnimatedMesh.h. The map has a pair of its own (0x00BD9080 and 0x00BD90C0), so the second pair belongs to the class around it. ~CEngineInternalPrimitiveAnimatedMesh 0x00BD9250 expands the same destructor on +0xD4. Both rows change from strong to pick-any and stand on the gate's list for that (HOME_CHANGE.tsv).

**Other functions that change from strong to pick-any.** 0x00B6BAB0 is an instance of a function template; 0x00C449A0 is a deleting destructor. SELX

## Copies

**In the kit's rows.** The objects hold no copy that differs from its home, called addresses included. Copies with a home outside the kit, among them: `??_GCShaderBase` 0x00987D10 (in 0x00B5A0D0, 0x00B6B700, 0x00B6BAB0), `??_GCVertexShader` 0x009C1AE0 (in 0x00B6B700, 0x00B6BAB0), and in 0x00C449A0 `??_GCCodaSource` 0x00C3CFC0, `??_GCCodaObject` 0x00C4CF80, `??_GCCodaObjectBase` 0x00C3C840, `CCodaSource::Is3D` 0x00C3CFA0 and `IsCreated` 0x00C3CFB0. Each equals its home.

**Copies outside the kit (step 6b).** COPIES

**Old name without an address (NOHOME_BOOK.tsv, 1 line).** 0x00BD9250 has a local model of the map and emits an unused inline destructor under the old stand-in name of 0x00BD9200. The copy equals retail at that address (66 bytes). The row itself stays as it is.

**As at HEAD, not changed here.** 0x00B5A1D0 holds a pick-any copy of 0x00B5A0D0, whose definition is strong.

## Open work: 0x006D41F0, CPersistTraits<std::pair<CCharString, long> >::TransferIn

B's draft needed a header of its own for one string comparison and is not taken. Fable.exe (295 bytes) expands `CBasicString<char>::operator==(const char*)` 0x004115A0 at the first of three comparisons and calls it at the two others. What was tried, on the real classes of the shared headers:

- four operator forms (FABLE_RETAIL_ACTION_INPUT_STRING_COMPARISON_PASS32 and _CBASICSTRING_TEXT_EQ_COMPARE_ZERO, each with and without _CBASICSTRING_COMPARE_BODY), each with and without forced expansion;
- two source shapes: nested tests, and early returns;
- no flag, /d2inlT 20 to 395, /d2inlS 10 to 80, and pairs of both.

Results: all three expanded 307 bytes, none expanded 287 bytes, or other parts are lost (206 to 277, 265, 349, 407 bytes). No form gives 295. The switches of the result lie at T 147/148 and at S 74/76. One expanded call before two real ones looks like the compiler's size budget for the function: it is used up after the first. So a different text further up in the same function is the next thing to look at.

## Checks

**Bytes and call targets.** Every row's own function was compiled and compared with Fable.exe: the bytes with the relocation fields masked, and the length. All 15 are equal, and every call and data reference with a known name goes to the address it has in Fable.exe.

**Signatures.** pdb_sig_check.py on all new names: one hit, `operator<(const SRegionLookupKey&, const SRegionLookupKey&)` 0x00C466C0. The PDBs have an operator< for another class, CStreamingGlyphAdjustment; that is another function.

**Tests.** The test of 0x00C449A0 is new and runs the row's own source; the old one tested a copy of the code. The other 14 tests are unchanged. All 15 pass (logs/kit_tests.log).

**Local models.** LOCALS

**Names this kit helps to close.** 0x0099EAE0 `CCharString::~CCharString` (one caller, 0x00A3F470) and 0x00A01B50 `CBaseIntelligentPointer::GetPItem` (one caller, 0x0090F110).

**Names closed.** EXPECTED_MOVES.tsv: MOVES

**LEFT.tsv.** LEFTX

**Not checked.** The game was not run.

## Landing

- Queue subject: land: 15 rows, the last single names of the original lists take their real names
- Body: among them the cache class of the animated mesh, the two vertex shader ranges, the scalar deleting destructor of the GameCODA 2D source and sal_levelToGain. A comparator group takes the key type of its operators. Callees get the names their homes have. The function of every row equals Fable.exe. One add-only opt-in each in engine/CCoda2DSource.h and engine/CEngineInternalPrimitiveAnimatedMesh.h. Built from account B's hand-over.
