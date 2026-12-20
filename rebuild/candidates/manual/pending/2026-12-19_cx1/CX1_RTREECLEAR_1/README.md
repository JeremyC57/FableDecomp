# CX1_RTREECLEAR_1: three lone tree clear bodies over proven _M_erase callees become STLport's _Rb_tree::clear and leave the ?CTCCarryable_OnKill stand-in

CX1 link-first hand kit (link-first, RTREECLEAR (coordinator: CX1-owned lone 51-byte _Rb_tree::clear bodies, B_RTREECLEAR_2 form, one-source:callee-tree, no pair order needed): 0x0079F070 / 0x00566BA0 / 0x00720130). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/CX1_RTREECLEAR_1.tsv`, `logs/edits.patch`). Built at 8943a6176a. Gated at 8943a6176a: `KIT_CX1_RTREECLEAR_1_GATES_PASS` (`logs/land_check.log`).

**Rows (3).** 0x0079F070 `?clear@?$_Rb_tree@PAVCThing@@PAV1@U?$_Identity@PAVCThing@@@std@@U?$less@PAVCThing@@@3@V?$allocator@PAVCThing@@@3@@std@@QAEXXZ` (was `?CTCCarryable_OnKill@@YIXPAVCTCCarryable@@@Z`), 0x00566BA0 `?clear@?$_Rb_tree@W4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@U?$pair@$$CBW4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@M@std@@U?$_Select1st@U?$pair@$$CBW4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@M@std@@@4@U?$less@W4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@@4@V?$allocator@U?$pair@$$CBW4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@M@std@@@4@@std@@QAEXXZ` (was `?CTCCarryable_OnKill@@YIXPAVCTCCarryable@@@Z`), 0x00720130 `?clear@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@U?$pair@JVCDateAndTime@@@std@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@U?$pair@JVCDateAndTime@@@std@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@U?$pair@JVCDateAndTime@@@std@@@std@@@3@@std@@QAEXXZ` (was `?CTCCarryable_OnKill@@YIXPAVCTCCarryable@@@Z`).

**Headers.** No header change. Both rows use the landed FABLE_RETAIL_STLP_MAP STLport 4.6 tree and spell the instantiation with an explicit `template void std::_Rb_tree<...>::clear();`.

**Form.** Each row is an explicit instantiation of STLport 4.6 _Rb_tree::clear() on its callee's tree type: when the tree holds nodes, _M_erase on the root (header->parent), then the header's left / parent / right reset and the count zeroed. Both leaves are relocation-only against retail. The callee spelling changes from the row-local ?Detach_<addr>@CTCCarryable@@QAEXI@Z to the proven STLport _M_erase spelling at 0x0079EEC0 / 0x00566110 / 0x0071F8F0 (HAND.in).

**Identity.** The tree type is the proven callee's. Exe call xrefs of each _M_erase show the tree's destructors and this row only, so each row is its tree's own clear (batch-3 ruling: a lone clear body over a proven callee needs no pair order). Both rows are unreferenced in Fable.exe (/OPT:NOREF). Descriptive basis one-source:callee-tree: no PDB name set holds STL instance names.

**Stand-in.** ?CTCCarryable_OnKill@@YIXPAVCTCCarryable@@@Z stays the self of the other bodies of this shape (a group-1 collision); this kit takes three addresses off it (0x00720130 joined after LF17_RTREECALLEE_3 landed).

**Exact-spelling binders (curbind current-sha + exe xrefs, at the build HEAD 8943a6176a).** None: the three rows are unreferenced in Fable.exe, and no landed object binds ?CTCCarryable_OnKill@@YIXPAVCTCCarryable@@@Z at these addresses. hpcheck: all three rows have a current-sha census entry with a self line. No LEFT lines; no vftable rows.


**Link items cleared (3).** Net unresolved: -3 code spellings (the row-local callee spellings ?Detach_0079eec0 / ?Detach_00566110 / ?Detach_0071f8f0@CTCCarryable@@QAEXI@Z give way to the landed STLport _M_erase selves at 0x0079EEC0 / 0x00566110 / 0x0071F8F0), +0.

**Reservation check.** RESERVED_HIT 18: all three rows are in plan5 parked D6_shared_other (the coordinator assigned these CX1-owned clear bodies to CX1k).

**Moves (4).** 00566ba0 standin -> agree_descriptive; 0071f8f0 split_unknown -> agree_descriptive; 00720130 standin -> agree_descriptive; 0079f070 standin -> agree_descriptive.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: three lone tree clear bodies over proven _M_erase callees become STLport's _Rb_tree::clear and leave the ?CTCCarryable_OnKill stand-in, 3 rows, 4 tracker moves (CX1 kit CX1_RTREECLEAR_1)`
- Body: `The lone 51-byte tree clear bodies 0x0079F070 (set<CThing*>), 0x00566BA0 (map<CTCHeroOnlineScoreboard::EOnlineScoreboardActivity, float>) and 0x00720130 (map<CCharString, pair<long, CDateAndTime> >) become STLport 4.6 _Rb_tree::clear over their proven _M_erase callees, and the ?CTCCarryable_OnKill stand-in loses three addresses. Built at 8943a6176a: 4 moves expected (split_unknown -> agree_descriptive, standin -> agree_descriptive).`
