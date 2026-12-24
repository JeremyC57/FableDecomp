# C_LAST_1: 16 rows, the last single names of the original lists take their real names

Account C link-first kit, built from account B's hand-over (HANDOVER_2026-12-23, kit B_LAST_1, 16 rows). 0x006D41F0 and 0x00C449A0 are left out, see "Open work"; 0x00B5A1D0 and 0x00C5CA60 are added. It needs no other open kit. Two shared headers get additions: an opt-in in engine/CEngineInternalPrimitiveAnimatedMesh.h, and the struct SRegionNode in libpk/SRegionLookupKey.h.

## What changes

| Rows | Change | Basis |
|---|---|---|
| 0x00A787D0 | calls `insert_unique` 0x00A819B0 under its real name; the class comes from engine/CNavNavigableLeafNode.h | both PDBs for the row; the STLport instance as the landed 0x00A789F0 calls it |
| 0x00C46C40 0x00C46C60 0x00C46C80 0x00C46CA0 | the four comparators of the region map's node list: IsEqual, IsLess, IsKeyEqual and IsKeyLess of `PKCTRKeyedList<SRegionNode, SRegionLookupKey, &SRegionNode::GetKey>` (libpk/PKCTRKeyedList.h). They were `CUnprovenKeyedList_00c46c40` and `CUnprovenItem_00c46c40`. They call the key's operators 0x00C466B0 and 0x00C466C0 by their landed names | descriptive (libpk has no PDB and no RTTI), see below |
| 0x00C5C130 | `sal_levelToGain`, a thin row of 0x00C5CA60 now: a file static has no home outside its file. In 0x00C5CA60 two comment lines `Retail-asm-helper:` go: only a helper header may have them, and purity.py read the unit as a faulty helper header. Its evidence lines stay; both rows grade retail_asm | one source, GameCODA SDK 2.10 (SalSw2DVoice.obj); descriptive line |
| 0x00B88ED0 | calls `CDisplayManager::CopyBackBufferToTexture` 0x009BF5E0 with its real return type, CTexture& | both PDBs |
| 0x00BD91C0 0x00BD9200 | constructor and destructor of `CEngineInternalPrimitiveAnimatedMesh::CCache`, the class around one map | one PDB (FableWin) for the names, both PDBs for the flag, see below |
| 0x0090F110 | calls `CBaseIntelligentPointer::GetPItem` 0x00A01B50 with its real return type, through `CIntelligentPointer<CThing>::Get()` of the shared header | both PDBs. The name closes only with 0x00699090 as well |
| 0x00A3F470 | calls `CCharString::~CCharString()` 0x0099EAE0 (was `Part::Release`). Its own name stays `Pair::Destroy`: by the rule in EXTRA_RULES.md ("~pair without a PDB record, 0x00A3F470") the row may not take the compiler's name, because no PDB has the class and nothing proves both element types | both PDBs for the callee |
| 0x00B6B700 0x00B6BAB0 | `std::__uninitialized_fill_n` and `std::__uninitialized_copy` for CVertexShader, explicit instances of the shared STLport templates | the names that the landed callers 0x00B6C120 and 0x00B6C5D0 bind |
| 0x00B5A0D0 | the class takes its missing virtual functions in slot order, so that the row stores the class tables with retail's three slots | the slot 1 name GetDebugName (0x00987CF0), landed with C_COMP_1 |
| 0x00B5A1D0 | the constructor of the same class: its class declares the destructor and the three virtual functions it overrides; CSurface has its destructor body, CRenderTarget leaves its own to the compiler | at HEAD the object held a used copy of 0x00B5A0D0 that differed; both PDBs for the names |

**The names of the comparator group.** libpk has no PDB and no RTTI, and the GameCODA SDK does not have the list classes. Where each part of `PKCTRKeyedList<SRegionNode, SRegionLookupKey, &SRegionNode::GetKey>::IsEqual` comes from:

| Part | Source |
|---|---|
| `PKCTRList` | the trace string `d:\dev\audio\ver_fable_1.5_b\libpk\PKCTRList.h` in Fable.exe; libpk names its classes after their files (PKCTRArray.cpp, PKCTRMorphable.cpp, PKCTRRedblackTree.cpp) |
| that there is a keyed list below it | read in Fable.exe: the lists without a key report "Cannot resolve access to a key object in a list!" from two of these four slots; this group compares a key there |
| `PKCTRKeyedList` and its parameters, the four function names | a guess, in the spelling of the landed instances (0x00C0A010, 0x00C09D20, 0x00C24D10) and of libpk/PKCTRKeyedList.h |
| the item is the region map's node | read in Fable.exe: the four functions stand in slots 0 to 3 of the tables 0x012B7DB0 and 0x012B7DF8, and the map's destructor 0x00C46860 stores the second. Slots 8 and 10 to 15 of both tables are landed as members of `PKCTRList<SRegionNode>` |
| `SRegionNode`, `SRegionLookupKey` | guesses, landed names: the 16-byte node of 0x00C465B0, 0x00C465E0 and 0x00C46860, the key of 0x00C466C0 and 0x00C46550 |
| `GetKey` | a guess: the functions read the key at +0x04 of the item; the landed lists have a getter of this name |

R1's list classes for the sound lane (libpk/CRegionNodeList.h) give the four functions the same symbols letter for letter, so the lane does not change them again. SRegionNode itself goes into libpk/SRegionLookupKey.h beside its key, without a switch: only 0x00C466B0 includes that header, and its object stays byte-equal. 0x00C465F0 shows the layout: 16 bytes from `new`, the visited flag at +0x00, the key at +0x04. The landed rows write the key as three words.

**0x00C5C130 and the comment lines of 0x00C5CA60.** ASM_RULES.md (line 22) puts the line `Retail-asm-helper:` into a helper header. 0x00C5CA60 is a row source, has no asm of its own and carries two such lines (FtoL, LIBPK_POW10_BLOCK). For a thin row purity.py reads the included unit too; it takes the unit for a helper header, finds no asm block in it and refuses the thin row. So this is a wrong comment in the unit and not a question of the asm: the helpers stay in libpk/FtoL.h and libpk/Pow10.h, which carry the line rightly, and every `Retail-asm:` evidence line stays. Only the two comment lines go. The object of 0x00C5CA60 is byte-equal before and after. Output of purity.py:

| Row | At HEAD | thin row, unit as at HEAD | Kit |
|---|---|---|---|
| 0x00C5CA60 | retail_asm | retail_asm | retail_asm |
| 0x00C5C130 | retail_asm (text of its own) | naked_asm | retail_asm |

**0x00B5A1D0: CRenderTarget has no destructor of its own.** Its deleting destructor 0x009FBD00 (slot 0 of 0x0129C800) destroys the two surfaces at +0x14 and +0x04 and calls ~CBaseClass 0x0099A2E0. It never stores the class table 0x0129C800, which a destructor with a body of its own would do first. Ego_r.pdb and FableWin.pdb both have the destructor as compiler-generated.

**0x00BD91C0 and 0x00BD9200** (owner's rule of 2026-12-19, four conditions):

| Condition | 0x00BD91C0 `CCache()` | 0x00BD9200 `~CCache()` |
|---|---|---|
| PDB flag | method attributes 0x103 (compiler-generated) in the class records of Ego_r.pdb and FableWin.pdb | the same |
| Retail bytes | the class has one member, a map; the body is that map's: a new header node | `_M_erase` of the map, then the header node goes to the free list |
| Match | relocation match, 54 bytes | relocation match, 66 bytes |
| Name | FableWin.pdb has `??0CCache@CEngineInternalPrimitiveAnimatedMesh@@QAE@XZ` | FableWin.pdb has `??1CCache@CEngineInternalPrimitiveAnimatedMesh@@QAE@XZ` |

The rule names destructors and copy constructors. So the destructor is left to the compiler and the constructor's empty body is written out, by the rule for constructors, behind the opt-in FABLE_RETAIL_CENGINEINTERNALPRIMITIVEANIMATEDMESH_CCACHE_CTOR of engine/CEngineInternalPrimitiveAnimatedMesh.h. The map has a pair of its own (0x00BD9080 and 0x00BD90C0), so the second pair belongs to the class around it. ~CEngineInternalPrimitiveAnimatedMesh 0x00BD9250 expands the same destructor on +0xD4. Both rows change from strong to pick-any and stand on the gate's list for that (HOME_CHANGE.tsv).

**Other functions that change from strong to pick-any.** 0x00B6BAB0 is an instance of a function template. 0x00C46C40, 0x00C46C60, 0x00C46C80 and 0x00C46CA0 are members of a class template now.

## Copies

**In the kit's rows.** The objects hold no copy that differs from its home, called addresses included. Copies with a home outside the kit, among them: `??_GCShaderBase` 0x00987D10 (in 0x00B5A0D0, 0x00B5A1D0, 0x00B6B700, 0x00B6BAB0), `??_GCVertexShader` 0x009C1AE0 (in 0x00B5A1D0, 0x00B6B700, 0x00B6BAB0), and in 0x00B5A1D0 `??_GCSurface` 0x0041C9C0, `??_GCRenderTarget` 0x009FBD00 and `??_GCEngineScreenEffectColourFilter` 0x00B5BB00. Each equals its home. usedcopies.py prints one line for 0x00A3F470: that is the row's own function, not a copy. The row keeps the name `Pair::Destroy`, which 0x0070D510 has as well, as at HEAD, so the tool compares the two functions.

**Copies outside the kit (step 6b).** None that differs. 10 copies of the new names stand in landed objects outside the kit, among them all copies of the two CCache functions; each is identical to the kit's function (comdat_cmp).

**Old name without an address (NOHOME_BOOK.tsv, 1 line).** 0x00BD9250 has a local model of the map and emits an unused inline destructor under the old stand-in name of 0x00BD9200. The copy equals retail at that address (66 bytes). The row itself stays as it is.

## Open work: 0x006D41F0, CPersistTraits<std::pair<CCharString, long> >::TransferIn

B's draft needed a header of its own for one string comparison and is not taken. Fable.exe (295 bytes) expands `CBasicString<char>::operator==(const char*)` 0x004115A0 at the first of three comparisons and calls it at the two others. What was tried, on the real classes of the shared headers:

- four operator forms (FABLE_RETAIL_ACTION_INPUT_STRING_COMPARISON_PASS32 and _CBASICSTRING_TEXT_EQ_COMPARE_ZERO, each with and without _CBASICSTRING_COMPARE_BODY), each with and without forced expansion;
- two source shapes: nested tests, and early returns;
- no flag, /d2inlT 20 to 395, /d2inlS 10 to 80, and pairs of both.

Results: all three expanded 307 bytes, none expanded 287 bytes, or other parts are lost (206 to 277, 265, 349, 407 bytes). No form gives 295. The switches of the result lie at T 147/148 and at S 74/76. One expanded call before two real ones looks like the compiler's size budget for the function: it is used up after the first. So a different text further up in the same function is the next thing to look at.

**0x00C449A0, the one-object deleting destructor of CCoda2DSource.** Its class table 0x012B7B88 has its name only from the constructor 0x00C44580, which stands on a local class, and slots 3 and 8 are landed under stand-in names (0x00C449C0, 0x00C448A0). The four rows go into one later kit of the GameCODA family.

**0x00B5BB00**, the deleting destructor of the colour filter, and the member classes that 0x00B5A0D0 and 0x00B5A1D0 still write out themselves (CSurface, CRenderTarget, the shader data) are for a kit that brings both rows onto the shared headers.

## Checks

**Bytes and call targets.** Every row's own function was compiled and compared with Fable.exe: the bytes with the relocation fields masked, and the length. All 16 are equal, and every call and data reference with a known name goes to the address it has in Fable.exe.

**Signatures.** pdb_sig_check.py on all new names: one hit, `operator<(const SRegionLookupKey&, const SRegionLookupKey&)` 0x00C466C0. The PDBs have an operator< for another class, CStreamingGlyphAdjustment; that is another function.

**Tests.** All 16 tests test what they did; the four of the comparator group get the new name in their first comment line. All 16 pass (logs/kit_tests.log).

**Class tables.** vtgate2.py compares every slot with Fable.exe: all tables in the objects of 0x00B5A0D0, 0x00B5A1D0, 0x00B6B700 and 0x00B6BAB0 are complete and right. At HEAD five of the six in 0x00B5A1D0 were not.

**Rows that include the headers (--headers).** 35 rows and tests include one of them. The text changes for six: 0x00BD91C0, which switches the opt-in on, the four comparators, which are the users of SRegionNode, and 0x00C466B0, which is not in the kit. The object of 0x00C466B0 is byte-equal with the old and the new header, compared as a whole file.

**Local models.** No row brings a new class of its own (local_models.py: 0 new).

**Including rows.** 0x00C5C980 includes the text of 0x00C5CA60; its file does not change and its function stays equal.

**Link (step 7b).** The kit's objects link without LNK2005 (HEAD: two lines). One pair stays as at HEAD: 0x00B5A1D0 has an inline `CRenderTarget::CRenderTarget()` that is also the name of 0x009F9CD0; Fable.exe has it inline in 0x00B5A1D0 too.

**Names this kit helps to close.** 0x0099EAE0 `CCharString::~CCharString` (one caller, 0x00A3F470) and 0x00A01B50 `CBaseIntelligentPointer::GetPItem` (one caller, 0x0090F110).

**Names closed.** EXPECTED_MOVES.tsv: 12 (0x00A819B0, 0x00B6B700, 0x00B6BAB0, 0x00BD91C0, 0x00BD9200, 0x00C466B0, 0x00C466C0, 0x00C46C40, 0x00C46C60, 0x00C46C80, 0x00C46CA0, 0x00C5C130).

**LEFT.tsv.** Empty. Three call targets keep two names, as at HEAD: the homes 0x00B59730 (`~CEngineComponent`, landed non-virtual), 0x00BD8A10 (`_M_erase` of the cache map) and 0x00C59960 (`PanToGains`) are landed under other names than the PDB, STLport or SDK names used here.

**Not checked.** The game was not run.

**Gate.** The full gate passed on 193410b582 (logs/land_check.log). Stage sha: b5d3a7611ee4c5826382ab81d85034bc7cccd380.

## Landing

- Queue subject: land: 16 rows, the last single names of the original lists take their real names
- Body: among them the cache class of the animated mesh, the two vertex shader ranges and sal_levelToGain. Four comparators of the region map take the names of their list class. Callees get the names their homes have. The function of every row equals Fable.exe. A constructor holds no wrong copy of its class's destructor any more. One add-only opt-in in engine/CEngineInternalPrimitiveAnimatedMesh.h, and the node of the region map in libpk/SRegionLookupKey.h. Built from account B's hand-over.
