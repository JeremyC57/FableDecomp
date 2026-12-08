# Landing DEF54 (2026-12-08): the String and base CActionParam `??_G` bindings, closing Q50-2

Three runs land (6 rows) in two passes, with 4 tracker moves. With them, all seven CActionParam-family `??_G` spellings are bound at their
retail addresses: base, String, Float, State, ULONG, SLONG and EBOOL.

| record | rows | kind |
|---|---|---|
| this (st) | The String binding: 0x0054DB10 `??_GCActionParamString@NUISystem@@UAEPAXI@Z` (FableWin, one PDB) onto engine/NUISystem_CActionParamString.h with new add-only INLINE_CTOR / INLINE_DTOR opt-ins (both PDBs: the dtor is user-declared public virtual). 0x0055FEC0 and 0x0055B040 define INLINE_DTOR through a new add-only opt-in in engine/NUISystem_CClickable.h (Q53-3). 0x0054DF50 changes one line in its kept local model | binding + port x3 |
| `..._ct` | 0x0054DAE0 respelt to `??0CActionParamString@NUISystem@@QAE@AAVCWideString@@@Z` (Ego_r + FableWin), from the unscoped const-reference form. It uses st's in-class ctor, emitted as a pick-any COMDAT. The stale `??_7CActionParamString@@6B@` line at 0x01249520 is deleted | respell |
| `..._bb` | The base binding, last: 0x0041C88F `??_GCActionParam@NUISystem@@UAEPAXI@Z` (Ego_d, one PDB), ported onto engine/NUISystem_CComponent.h with `/Os` kept and a new test. The stale `??_7CActionParam@@6B@` line at 0x0122F83C is deleted. 23 `/O2` copies are added to RETAIL_DISCARDED.tsv | binding |

`rebuild/candidates/manual/naming/RETAIL_DISCARDED.tsv` now holds 35 lines (bu 3, bl 9, bb 23). All are one shape: symeq 47f4026e5097,
retail 0x0054A480's `/O2` body. Each line has its Q52-2 reachability chain, with every `??_E` weak record read from the object.

## Rulings
1. **Q54-1 (coordinator): ct lands as built.**
   - The in-class COMDAT ctor form is kept because the out-of-line form added a new LNK2005 against the landed COMDAT copies (R52-1;
     `evidence/try1_outofline/`).
   - The TU-local helper `NewActionParamString` exists only to make the TU emit that ctor, as the 72 CActionParam rows' `MakeOne` helpers do.
     It has no retail address, so there is no descriptive_names line. It is scaffolding, not retail code.

## Coordinator checks
- Both headers are unchanged since the agent's worktree, and add-only apart from static asserts pinned at their old lines. DEF54 proved all
  108 includers preprocess identically with and without the change (Q53-3). Nothing changed since the worktree names CActionParam or these
  headers.
- **Pass 1 (st, ct):**
  - land_check pre PASS; land 4 / 1, 0 held; multi-target lines 22 → 21.
  - Tracker: exactly 2 moves, 0x0054DAE0 and 0x01249520 split_fixable → agree_pdb.
  - pk OK; witness OK.
- **Pass 2 (bb):**
  - pre PASS; land 1.
  - Tracker: exactly 2 moves, 0x0041C88F agree_std → agree_pdb and 0x0122F83C split_fixable → agree_pdb.
  - pk OK; witness OK.
- **Object-level gate (`coordinator/OBJECT_GATE.txt`).** The 78 landed objects that define a family `??_G` or the String ctor (DEF54's census
  of 845 sources) were compiled by the catalog route and pk_all'd with the landed bindings:

  | spelling | EQ | NEQ |
  |---|---|---|
  | base | 54 | 23 |
  | String `??_G` | 4 | 0 |
  | String ctor | 3 | 0 |
  | Float | 1 | 0 |
  | State | 7 | 0 |
  | EBOOL | 5 | 0 |
  | ULONG | 18 | 3 |
  | SLONG | 38 | 9 |

  - Every NEQ is a RETAIL_DISCARDED line, and every line was seen NEQ.
  - All 35 copies are symeq 47f4026e5097, relocations included.
- Nothing defines the made-up unscoped `??_GCActionParam@@UAEPAXI@Z` any more.
- Derived lines: all `??_E`; none applied.
- agree_pdb is now 34,121.
- F54-8 (process): DEF54 briefly wrote two scratch lists into the repo's empty `x/` and moved them out. The working tree was clean at landing.

## Open (`PRIORITY def55`, from the def52 / def53 lines)
- The NUISystem_CComponent.h port of 0x00535AB0 / 0x00535AC0 / 0x0054DF50.
- 0x00592BCE.
- The CTCFishing.h port.
- The four Q50-1 opt-out re-ports.
- The 53 flattened sources.
- F49-5, 0x004292C0, the C-pragma probe, and the DEF51 / DEF50 scope-4 list.
