# Landing DEF30 (2026-12-07): nf (four CList-area respells + clear), ss (CList::SaveState, R29-2 resolved), pe (CMenuEntry::ProcessEvent)

| record | rows | kind |
|---|---|---|
| this (nf) | 0x0053E8B0 `CMenuEntry::GetActions`, 0x00535FBE `CCountedPointer<CListArrow>::ShareData`, 0x0053C94A / 0x0053C965 STLport `_List_base<pair<long,long> >` ctor / dtor, and 0x0053C8A9 `_List_base<pair<long,long> >::clear` (the dtor's callee, unbound until now; one unit with 0x0053C965, TABLE_CHANGES add witnessed by it); ports onto the shared headers, no header change; relabel x5 | port x5 |
| `..._def30_ss` | 0x0053852B CList::SaveState (DEF29's held run, with `#pragma optimize("s", on)` after the includes): 5 deletes + 3 adds re-checked | port |
| `..._def30_pe` | 0x0053D200 CMenuEntry::ProcessEvent onto the shared headers; add-only NUISystem_CMenuEntry.h `FABLE_RETAIL_CMENUENTRY_GOFORWARD_BACKWARDS` (the override, GoForward / GoBackwards at slots 155 / 156, Ego_r + FableWin; HEAD had them as OnUnselected / OnSelected); 3 deletes of made-up globals only this row witnessed | port |

## Rulings
- **R30-1 granted (resolves R29-2).** With the size pragma after the includes, the header's inline functions compile at the TU's /O2 and the
  row's body at /Os: every gained pick-any copy equals retail (`_M_decr` 0x0041C7B0 8 v 8 EQ, `_M_incr`, `operator!=`, the leaf-referenced
  insert 0x0053CA7B EQ), pk 0 NEQ with no waiver, and the leaf is unchanged (50 v 50). 355 landed rows already place the pragma after an include.
- **0x013B8AA0 is not a descriptive name.** DEF30 proposed `?g_MenuTimer@@3NA` (the spelling GoForward 0x0053D720 already binds) as a style
  name. Ego_d carries `?GLastInputTime@CMenuEntry@NUISystem@@1NA`, a protected static double of CMenuEntry; 0x013B8AA0 holds a double written
  and read only by CMenuEntry members (GoForward, GoBackwards, ProcessEvent: the last menu-entry action time) and sits next to the CMenuEntry
  static GForceProcessing 0x013B8AA8. That one-PDB-set name is the evidence-best spelling, so no descriptive line was added; the respell across
  0x0053D720 / 0x0053D200 / 0x0053DDD0 and NUISystem_CMenuEntry.h is `PRIORITY def31`. The landed `g_MenuTimer` is debt until then.
- **The fifth nf row (0x0053C8A9) accepted**: the respelt dtor calls it, and it binds by a witnessed add.

## Coordinator checks
Header base unchanged since the agent's worktree (f704072eed); hdrcheck2 `=same`, 48 includers identical (pe). land_check pre PASS x3
(catalog flags); land 5 + 1 + 1, 0 held. pk PASS x3 (0 NEQ). Witness OK x3, no derived lines. Tracker exactly the 6 expected moves (0x00535FBE,
0x0053E8B0, 0x0053CB20 to agree_pdb; 0x0053C8A9, 0x0053C94A to agree_std; 0x013B8AA8 to agree_unverified); agree_pdb 33,704, agree_std 5,492.

## Open (`PRIORITY def31`)
The GLastInputTime respell; 0x0053DDD0 GoBackwards and 0x00587A41 DeleteMenuComponents; binders 0x006DB7E0 / 0x0056FC5D of 0x0053C965 (made-up
`??1CPickupList@@QAE@XZ`); campaign runs 4-5; 0x0062A180 and the CWorld rows.
