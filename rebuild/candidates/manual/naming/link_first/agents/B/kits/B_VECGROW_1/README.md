# B_VECGROW_1: fourteen vector growth functions, three fill inserts, three block copies and eight STLport helpers use the shared vector and take their STLport names

Account B link-first kit (B4). Built with `respell_batch.py prep / build` of FullDecomp (hand row edits; `logs/B_VECGROW_1.tsv`, `logs/HAND.tsv`, `logs/edits.patch`).
Built at 7ca0c511e49. Gated at 9b3f8c1fd8. It needs no other open kit.

**Problem.** These 28 functions are members of std::vector<T> and the STLport algorithms they call. Each row had a vector or element class of its own, so its symbol was not the one that its callers bind, and a link leaves the calls open. All 28 are explicit instantiations of stlport/fable_containers.h on the element's shared header now. No header changes.

| Row | Function | Element | How the element is known |
|---|---|---|---|
| 0x0046EB9E | _M_allocate_and_copy | C2DVector | called by operator= 0x0046EABD; three such members in CPlayerGuiDef (Ego_r.pdb) |
| 0x00674030 | _M_allocate_and_copy | pair<EExpressionType, CExpressionSet::CEntry> | called by operator= 0x00674400, the entry vector of CExpressionSet::Expressions |
| 0x00AE5A30 | _M_allocate_and_copy | C3DVertexBlend2 | called by operator= 0x00AE6690 |
| 0x00470BF0 | _M_insert_overflow | pair<unsigned long, CDefString> | called by _M_fill_insert 0x00470A9C |
| 0x004EDD13 | _M_insert_overflow | CPrizeScoreDef | called by _M_fill_insert 0x004EDB3E; stride 0x30 |
| 0x0052A960 | _M_insert_overflow | ThingLList | called by _M_fill_insert 0x0052B150; CThingManager::UpdateLists |
| 0x00710980 | _M_insert_overflow | short | CAnimSet::AddAnim 0x0070D2F0 appends to CAnimSet::Anims |
| 0x00755350 | _M_insert_overflow | pair<float, const CAnimationEntry*> | called by CTCLook::UpdateTurningAnims 0x00754050 |
| 0x0081C160 | _M_insert_overflow | CSkeletalMorphs::CEntry | called by _M_fill_insert 0x0081CF90, which resize 0x0081DF50 calls |
| 0x009E3330 | _M_insert_overflow | CVertexBufferWin32* | called by _M_fill_insert 0x009E3430; CFontManager::VertexBuffers |
| 0x00AE6A70 | _M_insert_overflow | C3DQuad2 | called by _M_fill_insert 0x00AE6E60, which resize 0x00AE7AA0 calls |
| 0x00B43E10 | _M_insert_overflow | CEngineMap* | called by _M_fill_insert 0x00B43F80; CEngineWorldMap::MapList |
| 0x0047C140 | _M_insert_overflow | CHeroLogBook::CHeroLogBookEntry | called by CHeroLogBook::AddLogEntry 0x0047AD46 |
| 0x00720F40 | _M_insert_overflow | pair<CSkeletalMorphs::CEntry, float> | called by AddMorph 0x0071CF70 |
| 0x008F6BB0 | _M_insert_overflow | CHeightMapCell | called by _M_fill_insert 0x008F6C90 |
| 0x0098D240 | _M_insert_overflow | C4DVector | called by push_back 0x0098D820 |
| 0x004117C0 | _M_insert_overflow | CActionInputControl | see the next paragraph |
| 0x00411DB0 | _M_fill_insert | CActionInputControl | see the next paragraph |
| 0x0052B9D0 | _M_fill_insert | CThingTypeInfo | called by resize 0x0052BEA0, the vector at +0x3C of CThingManager |
| 0x00759290 | _M_fill_insert | pair<EBodyLocation, CWoundMorphs::CEntry> | HEAD's element, now in STLport's spelling |
| 0x0040FF80 | __uninitialized_copy | CActionInputControl | called by 0x004117C0 and 0x00411DB0 |
| 0x0040EAC0 | __uninitialized_fill_n | CActionInputControl | the same |
| 0x0040E9A0 | fill | CActionInputControl | called by 0x00411DB0 |
| 0x00527BB0 | __uninitialized_copy | CThingTypeInfo | called by 0x0052B3D0 and 0x0052B9D0 |
| 0x00526E40 | __uninitialized_fill_n | CThingTypeInfo | the same |
| 0x00526FE0 | __copy_backward | CThingTypeInfo | called by 0x0052B9D0 |
| 0x00527C10 | fill | CThingTypeInfo | called by 0x0052B9D0 |
| 0x00758220 | fill | pair<EBodyLocation, CWoundMorphs::CEntry> | called by 0x00759290 |

**The 28-byte element is CActionInputControl.** HEAD had 0x004117C0, 0x00411DB0, 0x0040FF80 and 0x0040EAC0 on a subtitle camera tag, after a catalog label (pair<float, CSubtitledMessage::CCameraTag>), and 0x0040E9A0 on CHeroMarriageInfo. Three things speak for CActionInputControl:
- resize 0x004129F0 of vector<CActionInputControl>, landed under that name, calls 0x00411DB0. The other way in is the tail jump at 0x00412850. The other four functions are called from this group only, but for one call of 0x0040EAC0 at 0x0040FFFA, in a stub without a row.
- The name lists of Ego_r.pdb and FableWin.pdb both have vector<CActionInputControl>.
- HEAD's note in 0x0040EAC0 says that the camera-tag pair, tried with and without STLport's copy constructor, did not give the retail bytes, so the row used a flat record of seven words. With the shared CActionInputControl the shared template gives them without any help.

**Compiler flags.** Fifteen rows get /Gr (CATALOG_EDITS.tsv, `-` to `/O2 /Oy /W3 /Gr`). 0x0052A960 and 0x0040FF80 have it at HEAD. In all fifteen, retail passes the first two arguments of STLport's free functions in ecx and edx, which is __fastcall. The old rows wrote __fastcall into their own copies of those functions; the shared header leaves it to the flag.

| Row | Retail |
|---|---|
| 0x004117C0 | 0x0041180F and 0x00411818 load edx and ecx for the call of 0x0040FF80 at 0x0041181B; result and tag are pushed |
| 0x00411DB0 | the same for 0x0040FF80 at 0x00411E51 (edx from ebx at 0x00411E4B), 0x0040EB60 at 0x00411E6C, 0x0040E9A0 at 0x00411E7B |
| 0x0047C140 | 0x0047C18D loads edx and 0x0047C196 ecx for the call of 0x0047B670 at 0x0047C199 |
| 0x0052B9D0 | 0x0052BA51 loads ecx and 0x0052BA57 edx for the call of 0x00527BB0 at 0x0052BA5D |
| 0x00720F40 | 0x00721018 loads edx for the call of 0x0071F180 at 0x00721021; that function starts with `cmp ecx, edx` |
| 0x00759290 | 0x0075930D loads edx and 0x0075930F ecx for the call of 0x007586E0 at 0x00759311 |
| 0x008F6BB0 | 0x008F6BFD loads edx and 0x008F6C06 ecx for the call of 0x008F6800 at 0x008F6C09 |
| 0x0098D240 | 0x0098D27D loads edx and 0x0098D286 ecx for the call of 0x0098BF70 at 0x0098D289 |
| 0x0040E9A0 | reads first and last from ecx and edx: `mov eax, ecx`, `cmp eax, edx`; `ret 4` for the one stack argument |
| 0x0040EAC0 | reads n and first from edx and ecx: `test edx, edx`, `mov eax, ecx`; `ret 8` |
| 0x00526E40 | `test edx, edx`, `mov esi, ecx` at 0x00526E43; `ret 8` |
| 0x00526FE0 | `mov esi, edx` at 0x00526FE1, `sub edx, ecx`; `ret 0Ch` |
| 0x00527BB0 | `mov ebx, edx` at 0x00527BB2, `mov esi, ecx`; `ret 8` |
| 0x00527C10 | `mov ebx, edx` at 0x00527C12, `mov esi, ecx`; `ret 4` |
| 0x00758220 | `mov eax, ecx`, `cmp eax, edx`; `ret 4` |

Without /Gr the shared text gives 276 bytes for 0x0047C140 (retail 258), 234 for 0x008F6BB0 (219) and 222 for 0x0098D240 (207).

**engine/CHeroLogBook.h.** 0x0047C140 includes it and changes nothing in it. The kit that edited it, NE2_LINK_1, has landed; HEAD's file is the same as the one that kit staged. No order is needed.

**Opt-ins.** The rows define existing opt-ins only, and only the ones they need: every define line was taken out in turn and stays out where the row still matches. Sixteen rows need none.

**Tests.** All 28 rows have new tests that link with the row's object; the pass lines are unchanged. Most of the old ones tested a model of the function written into the test. `logs/kit_tests.log`.

**Copies.** Homes: 0x0040E9A0, 0x00526FE0, 0x00527BB0 go from strong to pick-any; the other 25 are pick-any at HEAD.
Step 6b compiled and compared 18 copies of the new names (kit rows and others) with their homes: 18 identical, 0 different
None of the 28 rows gains a pick-any copy of a name whose home is strong.
One differing pick-any copy stays in a kit row, exactly as at HEAD: 0x00470BF0 holds placement `operator new(unsigned int, void*)` with a frame (8 bytes, home 0x00405C10 has 5). It returns the same argument.

**Link order.** 0x0040FF80 and 0x004117C0 are not in LINK_BREAKING_OPEN. They are here because 0x00411DB0, which is, calls them under a made-up element. The other 26 are listed.

**Left.** 0x00710980 has a second binding, `vector@F@@`, from CAnimSet::AddAnim 0x0070D2F0, which has a vector class of its own.

**Proof that the leaves are unchanged.** `logs/leafeq.txt`.

**Moves.** EXPECTED_MOVES.tsv.

## Landing

- Queue subject: land: B_VECGROW_1, twenty vector members and eight STLport helpers come from the shared vector and take their STLport names
- Body: 28 rows. Growth, fill insert and block copy of vector<T> for nineteen element types, with the copy and fill helpers of three of them; the vector and element classes written into the rows go. The 28-byte element that was landed as a subtitle camera tag is CActionInputControl.
