# LF22_RBTREE_1: Six STLport red-black tree members leave their stand-in spellings for the instances their callers bind

LF3 link-first hand kit (group 1, collisions). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF22_RBTREE_1.tsv`, `logs/edits.patch`). Built at e4dbd47cf2. GATE_LINE

**Rows (6).** 0x004E6DF5 `??1?$_Rb_tree@JU?$pair@$$CBJVCEnginePrimitiveHandle@@@std@@U?$_Select1st@U?$pair@$$CBJVCEnginePrimitiveHandle@@@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJVCEnginePrimitiveHandle@@@std@@@2@@std@@QAE@XZ` (was `?OnReadFinished_3@@YIXPAUCActiveFile@@@Z`), 0x005BB090 `??1?$_Rb_tree@W4EClothingSuitPart@@U?$pair@$$CBW4EClothingSuitPart@@_N@std@@U?$_Select1st@U?$pair@$$CBW4EClothingSuitPart@@_N@std@@@3@U?$less@W4EClothingSuitPart@@@3@V?$allocator@U?$pair@$$CBW4EClothingSuitPart@@_N@std@@@3@@std@@QAE@XZ` (was `?OnReadFinished_4@@YIXPAUCActiveFile@@@Z`), 0x006DA040 `??E?$_Rb_tree_iterator@U?$pair@$$CBW4EDamageAttribute@@M@std@@U?$_Const_traits@U?$pair@$$CBW4EDamageAttribute@@M@std@@@2@@std@@QAEAAU01@XZ` (was `??E?$_Rb_tree_iterator@UCUnprovenValue_006da040@@U?$CUnprovenTraits_006da040@UCUnprovenValue_006da040@@@@@std@@QAEAAU01@XZ`), 0x006DA0B0 `??E?$_Rb_tree_iterator@U?$pair@$$CBW4EHeroExperienceStatCategory@@M@std@@U?$_Const_traits@U?$pair@$$CBW4EHeroExperienceStatCategory@@M@std@@@2@@std@@QAEAAU01@XZ` (was `??E?$_Rb_tree_iterator@UCUnprovenValue_006da0b0@@U?$CUnprovenTraits_006da0b0@UCUnprovenValue_006da0b0@@@@@std@@QAEAAU01@XZ`), 0x004E4108 `?clear@?$_Rb_tree@JU?$pair@$$CBJVCEnginePrimitiveHandle@@@std@@U?$_Select1st@U?$pair@$$CBJVCEnginePrimitiveHandle@@@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJVCEnginePrimitiveHandle@@@std@@@2@@std@@QAEXXZ` (was `?OnKill@T@@QAEXXZ`), 0x005BAC05 `?clear@?$_Rb_tree@W4EClothingSuitPart@@U?$pair@$$CBW4EClothingSuitPart@@_N@std@@U?$_Select1st@U?$pair@$$CBW4EClothingSuitPart@@_N@std@@@3@U?$less@W4EClothingSuitPart@@@3@V?$allocator@U?$pair@$$CBW4EClothingSuitPart@@_N@std@@@3@@std@@QAEXXZ` (was `?OnKill@@YIXPAUAutoTinyOwnedList@@@Z`).

**Headers.** none. Explicit instantiations of stlport/fable_map.h _Rb_tree / _Rb_tree_iterator members (the landed 0x004DD2B1 / 0x00514B50 / 0x005B16FF / 0x008B2400 forms).

**Source.** main 2026-12-21 scope: STLport helper ports by container family, group-2 split_unknown rows with one clean STLport spelling from a shared-header binder (FEASIBILITY R8a); the _Rb_tree family first.
**Binders.** Every outside binder compiles from shared headers and already spells the target std instance. Inside the kit, each ~_Rb_tree leaf's clear callee is respelt by a HAND line to the std spelling it takes here.
**Rows.** Two ~_Rb_tree with their out-of-line clear (size TUs: the clear rows keep HEAD's #pragma optimize("s")), two const_iterator operator++ (speed TU, _M_increment inlined).
**Home changes:** none. **Header changes:** none.

**Link items cleared (6).** group 2 split_unknown: each row's self spelling becomes the spelling its callers already use.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (6).** 004e4108 split_unknown -> agree_descriptive; 004e6df5 split_unknown -> agree_descriptive; 005bac05 split_unknown -> agree_descriptive; 005bb090 split_unknown -> agree_descriptive; 006da040 split_unknown -> agree_descriptive; 006da0b0 split_unknown -> agree_descriptive.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: Six STLport red-black tree members leave their stand-in spellings for the instances their callers bind, 6 rows, 6 tracker moves (LF3 kit LF22_RBTREE_1)`
- Body: `Six red-black tree helpers take the STLport names their callers already use instead of stand-in names. Built at e4dbd47cf2: 6 tracker moves expected (EXPECTED_MOVES.tsv).`
