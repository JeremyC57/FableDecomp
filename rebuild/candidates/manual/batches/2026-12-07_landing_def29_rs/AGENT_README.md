# runs/rs (DEF29, BRIEF_DEF29 scope 1): NUISystem::CList::RestoreState 0x00536C64 (1 row; land after su)

| row | kind | old self | new self |
|---|---|---|---|
| 0x00536C64 RestoreState | port (row-local padded CComponent / CList / CManager / LongList model -> shared NUISystem headers) | ?RestoreState@CList@NUISystem@@QAEXABULongList@2@@Z | ?RestoreState@CList@NUISystem@@UAEXAAUCListState@2@@Z (Ego_r + FableWin) |

## The type-7 child
`GetType() == 7` is `UI_TYPE_MENU_ENTRY` (NUISystem_enums.h, Ego_r enum record): the child is a NUISystem::CMenuEntry. Its slot 154
(vtable 0x0124662C) is 0x0053E8B0 `mov eax,[ecx+1A4h] ; ret` = PActions, Ego_r + FableWin
`?GetActions@CMenuEntry@NUISystem@@UAEPAV?$list@V?$CCountedPointer@VCAction@NUISystem@@@@V?$allocator@...@std@@@std@@XZ` (public virtual;
Ego_r release\ui_menu_entry.obj index 35, 7 bytes); slot 131 is the inherited public CComponent::ExecuteActions (0x005309B0). A
grandchild of `UI_TYPE_LIST` (8) becomes the current list (static_cast, no adjustment). State 5 = UI_STATE_LIST_ACTIVE.

## Headers (add-only; NUISystem headers are the DEF set, not in BRIEF_BEH35's)
- engine/NUISystem_CMenuEntry.h `FABLE_RETAIL_CMENUENTRY_GETACTIONS` (nested in ACTIONPARAMS + ACTIONLISTS, after slot 153): the GetActions
  declaration (slot 154). Declaration only. Its static assert was already pinned AT(90).
- engine/NUISystem_CManager.h `FABLE_RETAIL_CMANAGER_SETRESTORING`: FableWin.pdb `?SetRestoring@CManager@NUISystem@@QAEX_N@Z` (public,
  inline; one PDB set: used as proven, noted here), the sibling of the landed GETRESTORING opt-in. Retail stores +0xA4 in place.
- hdrcheck2 (evidence/HDRCHECK2.txt): default=same, every pre-existing macro =same; includer preprocess compare (transitive, src + tests):
  CMenuEntry.h 48 rows, CManager.h 376 rows, 0 differing (INCLUDERS_PP.txt). Both header bases equal /home/user/FableDecomp's.

## Checks (evidence/)
- Strict headers + strict leaf RELOCATION_MATCH PASS, no warning; HEAD strict = HEADER_POLICY. cmpfn: 130 v 130 instructions, equal
  (the one diff line is a trailing blank of the normalizer on `fld dword ptr [abs]`).
- pk_all v HEAD: 2 gained pick-any copies, `?_M_incr@_List_iterator_base@std@@QAEXXZ` (7 v 7) and `??9_List_iterator_base@std@@QBE_NABU01@@Z`
  (18 v 22), not leaf-referenced; symeq fcaef948326e / 032155c953b9 (SYMEQ.txt), the hashes landing def27_lr proved identical to HEAD's
  0x00535F38 and landed 0x0042B707 (NF532-4 identity waiver, as def28_cs). relsym 0 problems; the TU emits no vftable.
- MIVT (MIVT.txt): after su + rs (+ the derived slot lines) the three CList vftables have no CONFLICT slot left.
- EXPECTED_MOVES (measured after su, MOVES.txt): 1 move; identical with the derived lines applied.
- No table change, so no TABLE_CHANGES.tsv (as landing beh34_uES; the HEAD row bound nothing made-up; GetInstance is the PDB spelling). Catalog flags (no /Gr needed: pk is clean of
  the vector copy; the cs CList rows landed on the catalog flags). No relabel. Test: HEAD's (PASS).
