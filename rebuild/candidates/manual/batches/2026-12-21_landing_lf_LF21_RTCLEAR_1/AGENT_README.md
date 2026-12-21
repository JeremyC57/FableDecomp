# LF21_RTCLEAR_1: Four lone tree clear bodies over proven _M_erase callees become STLport's _Rb_tree::clear and leave the ?CTCCarryable_OnKill stand-in

LF3 link-first hand kit (group 1, collisions). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF21_RTCLEAR_1.tsv`, `logs/edits.patch`). Built at cb83d77876. Gated at cb83d77876: `KIT_LF21_RTCLEAR_1_GATES_PASS` (`logs/land_check.log`).

**Rows (4).** 0x00696B30 `?clear@?$_Rb_tree@W4EActionRegisteredType@@U?$pair@$$CBW4EActionRegisteredType@@V?$CCountedPointer@VCCreatureActionBase@@@@@std@@U?$_Select1st@U?$pair@$$CBW4EActionRegisteredType@@V?$CCountedPointer@VCCreatureActionBase@@@@@std@@@3@U?$less@W4EActionRegisteredType@@@3@V?$allocator@U?$pair@$$CBW4EActionRegisteredType@@V?$CCountedPointer@VCCreatureActionBase@@@@@std@@@3@@std@@QAEXXZ` (was `?CTCCarryable_OnKill@@YIXPAVCTCCarryable@@@Z`), 0x0069D8C0 `?clear@?$_Rb_tree@W4EMode@NCameraModes@@U?$pair@$$CBW4EMode@NCameraModes@@V?$CCountedPointer@VCBaseInit@NCameraModes@@@@@std@@U?$_Select1st@U?$pair@$$CBW4EMode@NCameraModes@@V?$CCountedPointer@VCBaseInit@NCameraModes@@@@@std@@@4@U?$less@W4EMode@NCameraModes@@@4@V?$allocator@U?$pair@$$CBW4EMode@NCameraModes@@V?$CCountedPointer@VCBaseInit@NCameraModes@@@@@std@@@4@@std@@QAEXXZ` (was `?CTCCarryable_OnKill@@YIXPAVCTCCarryable@@@Z`), 0x00797B20 `?clear@?$_Rb_tree@PAVCThingCreatureBase@@U?$pair@QAVCThingCreatureBase@@UPerCreatureInfo@CTCUnholyPower@@@std@@U?$_Select1st@U?$pair@QAVCThingCreatureBase@@UPerCreatureInfo@CTCUnholyPower@@@std@@@3@U?$less@PAVCThingCreatureBase@@@3@V?$allocator@U?$pair@QAVCThingCreatureBase@@UPerCreatureInfo@CTCUnholyPower@@@std@@@3@@std@@QAEXXZ` (was `?CTCCarryable_OnKill@@YIXPAVCTCCarryable@@@Z`), 0x00883DB0 `?clear@?$_Rb_tree@PAVCThing@@U?$pair@QAVCThing@@VCThingGraphicByPassFlagState@CScreenFilterEntry@CScreenEffectPriorityStack@NScreenEffect@@@std@@U?$_Select1st@U?$pair@QAVCThing@@VCThingGraphicByPassFlagState@CScreenFilterEntry@CScreenEffectPriorityStack@NScreenEffect@@@std@@@3@U?$less@PAVCThing@@@3@V?$allocator@U?$pair@QAVCThing@@VCThingGraphicByPassFlagState@CScreenFilterEntry@CScreenEffectPriorityStack@NScreenEffect@@@std@@@3@@std@@QAEXXZ` (was `?CTCCarryable_OnKill@@YIXPAVCTCCarryable@@@Z`).

**Headers.** none. Explicit instantiations of the shared stlport/fable_map.h _Rb_tree::clear (FABLE_RETAIL_STLP_MAP; the landed CX1_RTREECLEAR_1 / B_RTREECLEAR_2 form) over the shared engine headers; 0x00797B20 adds FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY.

**Source list.** GEN3 AGENT_ROWS (coordinator 2026-12-21): T fixed by the callee naming the instance (EXTRA_RULES 1d0a88ee9a). Checked against B's RTREECLEAR kits (B_RTREECLEAR_2..7, CX1_RTREECLEAR_1): no shared address.
**Which clear.** Exe call xrefs of each callee _M_erase (0x00696970, 0x0069D3D0, 0x00797840, 0x008834F0) hold exactly one body byte-identical to the 51-byte clear shape (except the call displacement), this row; the other callers are destructors / erase paths. So each row is its tree's own _Rb_tree::clear (the batch-3 ruling: a lone clear body over a proven callee needs no pair order). The paired clear bodies of this family in group 1 (two copies over one callee) are left for an R-B1-4 order kit.
**0x00883DB0.** The GEN3 sandwich evidence named the neighbouring set<CScreenEffectPriorityStack::CStackEntry*> tree; the call target 0x008834F0 is the map<CThing*, CThingGraphicByPassFlagState> _M_erase (landed, Leaf), which decides the type.
**Callee respell.** Each row's call moves from the row-local ?Detach_<callee>@CTCCarryable@@QAEXI@Z to the landed _M_erase self of the callee (HAND lines).
**Rows.** All four grade RELOCATION_MATCH (try at HEAD); no NEQ pick-any copy (0x00797B20 with MERASE_DECL_ONLY; the others emit EQ copies of their callee). Row-local CTCCarryable models leave.
**Held neighbour.** 0x00797C20 (held) is not touched: it is a different body over the same callee.
**Home changes:** none. **Header changes:** none.

**Link items cleared (4).** group 1 collision definers removed: ?CTCCarryable_OnKill@@YIXPAVCTCCarryable@@@Z loses 0x00696B30 / 0x0069D8C0 / 0x00797B20 / 0x00883DB0; the four row-local ?Detach_<callee>@CTCCarryable@@QAEXI@Z callee spellings give way to the landed _M_erase selves.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (5).** 00696b30 standin -> agree_descriptive; 0069d3d0 split_unknown -> agree_std; 0069d8c0 standin -> agree_descriptive; 00797b20 standin -> agree_descriptive; 00883db0 standin -> agree_descriptive.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: Four lone tree clear bodies over proven _M_erase callees become STLport's _Rb_tree::clear and leave the ?CTCCarryable_OnKill stand-in, 4 rows, 5 tracker moves (LF3 kit LF21_RTCLEAR_1)`
- Body: `Four tree-clearing helpers (the creature action registry, the camera mode registry, the unholy power creature map and the screen filter reset map) take STLport's _Rb_tree::clear name instead of a shared made-up stand-in, and call their trees' erase routines by their real names. Built at cb83d77876: 5 tracker moves expected (EXPECTED_MOVES.tsv).`
