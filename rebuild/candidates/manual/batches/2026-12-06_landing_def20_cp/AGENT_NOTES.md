# Agent DEF20 (2026-12-06): PRIORITY def21, the def lane after DEF19 (worktree wt_DEF20, HEAD 3b0b513016)

## Status
| hand-back | rows | state |
|---|---|---|
| runs/cp | ONE UNIT: 0x00537956 CList::ChangePosition (ported onto NUISystem_CList.h) + DEF19's 0x0052E9C0 CComponent::ChangePosition + 0x0055B9F0 CDraggable::ChangePosition; TABLE_CHANGES delete (QAE binder) + HAND_TABLE_CHANGES add (slot 31, witness 0x0053E950) | **READY** |
| runs/cc | ONE UNIT: 0x00532D90 ~CComponent, 0x005334A0 CComponent(long), 0x00533720 CComponent(const CComponent&) onto NUISystem_CComponent.h (4 new add-only opt-ins); TABLE_CHANGES 3 deletes + HAND_TABLE_CHANGES 7 slot adds | **HELD: RULINGS_NEEDED line 1** (complete otherwise: strict RM x3, relsym 0, land_check rest PASS) |
| held | 0x00530F30 / 0x00531000 / 0x0054E980 (rulings 2-3, not re-attempted), 0x0052EEC0 / 0x00531BA0, 0x0043F230, 0x0067CF40, campaign run 3, Ego_d default in NUISystem_CScrollingViewport.h, 0x0062A180 | not attempted (context) |

## Landing order
1. runs/cp (one unit; land TABLE_CHANGES, then apply HAND_TABLE_CHANGES.tsv or let the witness pass derive the same pair, not both).
2. runs/cc after the ruling (independent of cp; with cp landed its slot-31 line is SELF). Apply its HAND_TABLE_CHANGES after the land.

## T3 lines ported
runs/cp and runs/cc: none (land_check holds stage: no T3 line, live lock or open claim names any of the six rows).

## Headers
runs/cp touches none. runs/cc: engine/NUISystem_CComponent.h only (DEF19's NUISystem set, mine per BRIEF_DEF20; not in BRIEF_BEH24.md's set,
which is BEH23's plus CTCNoise.h / CThingSoundEmitter.h). Add-only: FABLE_RETAIL_NUISYSTEM_CCOMPONENT_STATES, _GETDATAFROMDEF, _COPY_CTOR,
FABLE_RETAIL_NUISYSTEM_CUIINTERFACE_INLINE_DTOR (each #ifdef / #else keeps the old line). hdrcheck2 default=same and every pre-existing macro
=same; 736 landed includers (src + tests) preprocess identically.

## What DEF20 learned (recipes)
- The CComponent ctor / dtor port onto the shared header matched first or second try: the shared STLport map / set / list / vector bodies
  reproduce retail's inlined construction and destruction; the dtor needed only the destruction-action list read into a local,
  FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL (the CCountedPointer range destroy 0x00535420 is /Gr), list::remove as an explicit specialisation
  under FABLE_RETAIL_STLP_LIST_REMOVE_DECL, and FABLE_RETAIL_STLP_RB_INCREMENT_SIZE_OWNER_PASS27 (drops a gained _M_increment NEQ copy).
- FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY changes ~CComponent's body (c2 needs the eraser body visible), so the map eraser COMDAT is unavoidable.
- vtgate2 cannot read the MI ??_7CComponent tables; gen/mivt.py reads them (llvm-readobj per-section relocations v rtti-vtables-full.tsv,
  self_symbols, reloc_bindings) and classifies every slot SELF / BOUND / NEW / CONFLICT.
- witness501s compiles /home/user/FableDecomp HEAD sources only: usable for landed witnesses (0x0053E950 for cp), not for unlanded run rows.
- Slot conflicts still open after cp + cc (respell follow-ups): 0x00531EC0 Update (QAE), 0x0052E710 ChangeState (`?ChangeState@CComponent@@QAEXH@Z`),
  0x0052E840 ProcessChangeState (QAE), 0x0052F140 (`RemoveChild` self is slot 89 FakeChildDying: NAME_FIXES), 0x0052EEC0, 0x00531BA0,
  0x00530F30 / 0x00531000 (held).

## Process
No git; wrote only under $A; every compile / grade / land_check waited on LANDING_IN_PROGRESS (one witness501s `pre`/`one` call on
0x0053E950 did not wait; it is read-only and no landing was in progress). witness501s compiles the repo's HEAD source, so it can witness
landed rows only.
- Process: a landing ran mid-session; I stopped two of my own background tasks (a waiting mkrun for a superseded run name and its watcher) with
  TaskStop; nothing else was killed. cp's ppcheck / stale were re-run after that landing (same / 0 stale); the worktree NUISystem_CComponent.h
  equals the repo's. cc's EXPECTED_MOVES was measured on HEAD without cp.
