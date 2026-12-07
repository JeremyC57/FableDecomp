# Landing DEF29 (2026-12-07): su (CList inline action setters + ShareData) and rs (CList::RestoreState); ss held

| record | rows | kind |
|---|---|---|
| this (su) | 0x0053CE97 SetActionOnScrollUp, 0x0053CED4 SetActionOnScrollDown, 0x0053CEAE `CCountedPointer<CAction>::ShareData`, one unit in the CList(long) ctor TU; add-only NUISystem_CList.h `FABLE_RETAIL_CLIST_INLINE_ACTION_SETTERS` (CCountedPointer.h unchanged); deletes the made-up `?ShareData@CActionPointer@NUISystem@@...` binder; /Gr (FLAGS.tsv) | port x3 |
| `..._def29_rs` | 0x00536C64 CList::RestoreState onto the shared headers; the type-7 child is UI_TYPE_MENU_ENTRY (CMenuEntry; slot 154 `CMenuEntry::GetActions`, Ego_r + FableWin); add-only NUISystem_CMenuEntry.h `FABLE_RETAIL_CMENUENTRY_GETACTIONS`, NUISystem_CManager.h `FABLE_RETAIL_CMANAGER_SETRESTORING` (SetRestoring: FableWin only, one PDB set) | port |

## Rulings
- **R29-1 (setters as in-class inline members): accepted.** Retail compiled them inline: Ego_r's release ui_list.obj emits them in its deferred
  inline block (setters at 89 / 90, ShareData at 87) and FableWin's debug ui_list.obj right after CList::CList in declaration order. VC7.1 /Os
  expands the PDB `CCountedPointer& operator=` only in a deferred inline setter, so the R28-1 route (a body change in CCountedPointer.h) is not
  needed; the PDB declaration stays as it is.
- **su /Gr:** granted as R27-1 (the CList /Gr unit); pre ran on the catalog flags, the flags were set before land.
- **R29-2 (run ss, 0x0053852B SaveState): held.** It gains a pick-any `?_M_decr@_List_iterator_base@std@@QAEXXZ` copy NEQ 8 v 8 at the table
  address 0x0041C7B0 (eax where retail uses edx), and no landed object carries an identical copy. A gained NEQ copy at a table address holds
  the row unless it is identical to a landed copy or the /Os-owner recipe covers it (BRIEF_DEF26 rule). Its run is kept in `held_ss/`.
- **HEADER_REQUESTS (stlport/fable_containers.h rbegin / rend): not granted now** (optional; nothing blocks on it; the header reaches every TU).

## Coordinator checks
Header bases unchanged since the agent's worktree (0664f0ec6e); hdrcheck2 `=same`; includer proofs 188 (su) and 48 + 376 (rs), 0 differ.
land_check pre PASS x2 (catalog flags); land 3 + 1, 0 held. pk: su 0 NEQ; rs's two findings are the gained `_List_iterator_base` copies with
the hashes landing def27_lr proved identical to landed copies (fcaef948326e, 032155c953b9; rs evidence/SYMEQ_coord.txt): NF532-4 identity
waiver. Witness OK x2; su derived 1 hand + 5 slot lines, the two `??_E` skipped, 4 applied. Tracker exactly the 4 expected moves before and
after (agree_pdb 33,692). The three CList vftables have no CONFLICT slot left.

## Open (`PRIORITY def30`)
SaveState 0x0053852B (R29-2); 0x00587A41 DeleteMenuComponents, 0x0053D200 CMenuEntry::ProcessEvent, 0x0053DDD0 CMenuEntry::GoBackwards (reuse
GETACTIONS); NAME_FIXES 0x0053E8B0 CMenuEntry::GetActions, 0x00535FBE ShareData<CListArrow>, 0x0053C94A / 0x0053C965 STLport selves; campaign runs
4-5; 0x0062A180 and the CWorld rows.
