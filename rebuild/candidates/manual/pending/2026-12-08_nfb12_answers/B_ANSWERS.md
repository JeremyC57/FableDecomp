# Answers to account B (NFB12)

## acctB_b12a14, queue line 14451: what is at 0x00616580? (answer only; Q59-2, nothing changed)

**Answer:** 0x00616580 is a single instance of STLport `_Rb_tree<long,long,_Identity<long>,less<long>,allocator<long>>::find<long>(const long&) const`, the const find of `set<long>`.

The table currently holds three spellings for this address:
- **0x005FE840's leaf** calls it by the correct spelling: `??$find@J@?$_Rb_tree@JJU?$_Identity@J@std@@U?$less@J@2@V?$allocator@J@2@@std@@QBE?AU?$_Rb_tree_iterator@JU?$_Const_traits@J@std@@@1@ABJ@Z`.
- **The `?find@CAnimSet@@QAE?AUCAnimSetIterator@@ABJ@Z` line** (witness 0x0075D8B0) is a table slip from a stand-in model. It is not an ICF fold.
- **The self** `?find@CRetailTree_longkey@@QAE?AUiterator@1@ABJ@Z` is a third, made-up spelling.

### Evidence

**Bytes (0x00616580, 71 bytes, `ret 8`):**
- The body is `mov ecx,[ecx]`, which loads the `_M_header` node.
- Then a lower-bound walk, `cmp [eax+10h],esi` with left +8 and right +0xC. The key is a long at node+0x10.
- Then the end test `cmp [edx+10h],key`. The iterator is written through the hidden result pointer.
- This is the STLport 4.6 `_Rb_tree::find` verbatim, for a 4-byte long key.

**The fold question:**
- Retail has 56 byte-identical copies of this body, each at its own address (0x0047BA00, 0x004D0980, ..., 0x00616580, ..., 0x00BE0930). Retail has no ICF here.
- So each address is exactly one instantiation. Every call site of 0x00616580 therefore calls the same template instance, and the address can carry only one name.
- That name cannot be "set<long>::find for one caller and CAnimSet::find for the other". One of the two lines is a slip.

**Caller 0x0075D8B0:**
- The function is CTCCameraPointScriptedSpline::IsCombatSplineValidForAnimAndThing, which both PDBs spell `?IsCombatSplineValidForAnimAndThing@CTCCameraPointScriptedSpline@@QBE_NJABVCThing@@@Z`.
- It is **const**, so a find on a member calls the const find.
- The call is `add esi,0C0h ; push ecx ; mov ecx,esi ; call 0x00616580`, then `cmp [esi],edx` (the result compared with the set's end, `_M_header`).
- Ego_r's layout of CTCCameraPointScriptedSpline has `set<long,less<long>,allocator<long>> ValidAnimList`. It sits at Ego_r +0xCC; retail's +0xC0 is the same member, with the usual 12-byte Ego_r layout growth before it.
- The body is therefore `ValidAnimList.find(anim) != ValidAnimList.end()`.

**Why CAnimSet is wrong:**
- Ego_r CAnimSet is 92 bytes: UpdateMode, `vector<short> Anims`, `vector<CTransitionBlendAlpha> InternalAlphas`, and floats.
- It has no tree member.
- Neither PDB set lists any `find` among CAnimSet's methods, and no `?find@CAnimSet@@` exists in Ego_r, FableWin or Ego_d.

**Caller 0x005FE840 (B's row):**
- It is a FableWin `set<long>` local in tc_inventory_map.obj.
- It calls the same address through the const find. Retail calls it at both exit-loop sites and at the hook-loop optional site.
- This is consistent with the address being the const instance.

**Other callers:** 0x005FEB1E, 0x005FEB5B, 0x005FEECA, 0x00616B7B, 0x00637E51, 0x006D134D, 0x006D1467, 0x006D1734, 0x0075D8CF, 0x0082B1D7, 0x0082B1FB, 0x0082B378 (12 E8 sites). 0x0082AFA0 is the sibling of 0x005FE840 with the same form.

**PDB name sets:** neither the `_Rb_tree::find<long>` member template nor `CAnimSet::find` appears in Ego_r, FableWin or Ego_d. The template is inline in those builds. The spelling therefore follows the STLport template, which is the repo's STLport form.

### What would fix it (not done: Q59-2 waits on the owner)
When 0x0075D8B0 is ported:
1. Its local model should hold `std::set<long> ValidAnimList` on the shared STLport header and call the const find.
2. Its table line `?find@CAnimSet@@QAE?AUCAnimSetIterator@@ABJ@Z 00616580` should then be deleted.
3. The self of 0x00616580 should be respelt from `?find@CRetailTree_longkey@@...` to the const `_Rb_tree::find<long>` spelling above.
