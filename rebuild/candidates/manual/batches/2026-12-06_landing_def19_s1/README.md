# Landing DEF19 (2026-12-06): `PRIORITY def20`, the NUISystem CComponent / CChangingStateComponent slot family (s1-s6, b1)

| record | rows | kind |
|---|---|---|
| this (s1) | 0x0041C640, 0x0041C650, 0x0041C580 (`vfunc_7` -> SetPreventObserving), 0x0053FC00 (`vfunc_144` -> GetScrollingSpeed), 0x0052EBB0, 0x0052EC60, 0x005309E0, 0x0052E6B0 | respell x8 |
| `..._def19_s2` | 0x0041C5E0, 0x0052C8B0 (IsZoomIndependent), 0x0052EC20, 0x0052F3E0, 0x005304C0, 0x00530530; TABLE_CHANGES deletes the made-up `?IsIndependentByDefault40@CChangingStateComponent@@QAE_NXZ` binder of 0x0052F1B0 | respell x6 |
| `..._def19_s3` | 0x00530460, 0x00530610, 0x00530780, 0x00530830, 0x005308F0 | respell x5 |
| `..._def19_s4` | 0x005309B0, 0x00533BA0; TABLE_CHANGES adds the STLport `vector<CCountedPointer<CComponent>>::insert` binding of landed 0x00535B10 | respell x2 |
| `..._def19_s5` | 0x00530690 | respell |
| `..._def19_s6` | 0x00531E50 onto add-only `FABLE_RETAIL_NUISYSTEM_CCOMPONENT_ACTIONSIAMPARAMOF` in engine/NUISystem_CComponent.h | port |
| `..._def19_b1` | 0x0052C780 + 0x00554110 as one unit; TABLE_CHANGES deletes the `?InternalChanged@CSprite@NUISystem@@UAEXXZ` binder | respell x2 |

Each old self (row-local model, free stand-in, `T::Get` / `T::Set` or QAE spelling) now carries its Ego_r + FableWin spelling over the shared
NUISystem headers (OnActivate / OnDeactivate are FableWin only: one PDB set, used as proven).

Coordinator checks: NUISystem_CComponent.h base unchanged since the agent's worktree (e43d3eaaab); the diff adds 6 lines inside a new `#ifdef`
nothing else defines (`NUISystem_CComponent_ACTIONSIAMPARAMOF.diff`); DEF19's includer proof 640, 0 differ. Hand step before pre: T3 nf378
lines 2813-2816 (0x0052EC20, 0x0052F3E0, 0x00530460, 0x005309B0) closed, each run being that port; after landing, nf303 line 555 (the
0x0052F1B0 binder, deleted by s2) closed (`T3_CLOSED.tsv`). land_check pre PASS x7; land 25, 0 held. pk 0 NEQ x7. Witness OK x6; s4 FAIL on
one control line, the row-local `?insert@?$CRetailVector@U?$CCountedPointer@VCComponent...` -> 0x00535B10 (witness 0x00533BA0, its only
emitter), which 0x00533BA0 no longer emits now it calls the std::vector `insert`; deleted by hand. Derived lines: the two NF501 adds (s2:
`?IsZoomIndependent@CComponent@NUISystem@@UBE_NXZ` -> 0x0052F1B0; b1: `?InternalChanged@CChangingStateComponent@NUISystem@@UAE_NXZ` ->
0x0052C780). The agent's 24 slot lines (`DERIVED_APPLICABLE.tsv`, from def18_vp2's SLOT_CONFLICTS) came without witnesses; re-derived by a
witness pass over the NUISystem ctor rows 0x00532D90 / 0x005334A0 / 0x00533720 / 0x0052CC50 / 0x0052CCA0 / 0x0052CCF0 / 0x0052D9E0 /
0x0053E950 / 0x0053F120 (23 found; 0x0052C780's is the b1 NF501 line); slotscreen ok 24 of 24, each target's manifest name checked, no
`??_E`. Applied: 25 adds + 1 delete (`HAND_TABLE_CHANGES_applied.tsv`). Tracker exactly the 26 expected moves before and after the table step
(agree_pdb 33,578, agree_std 5,470).

## Rulings on RULINGS_NEEDED.tsv
1. **cp waits for 0x00537956.** Port CList::ChangePosition 0x00537956 (its QAE binder onto 0x0052E9C0) and land cp with it, so 0x0052E9C0
   goes straight to agree_pdb with no interim split_fixable state (`PRIORITY def21`).
2. **0x00530F30 / 0x00531000 held.** Their TUs add STLport `list<CComponent*>::push_back` / `insert` copies NEQ to the retail copies the
   table binds (0x0042B6B8 / 0x0042AB8A). Not debt: first look for a landed emitter whose copy equals retail's (symeq census) or the STLport
   spelling whose O2 copy does; land when the gained copies are EQ or each NEQ copy is already NEQ in a landed object.
3. **0x0054E980 held** for the same reason (the noinline `__find` copy, 112 v 100 bytes, is leaf-called, so RN564-2 does not cover it).

## Follow-ups (`PRIORITY def21`)
0x00537956 + cp; the CComponent ctor rows 0x00532D90 / 0x005334A0 / 0x00533720 still use a row-local model with VPAD placeholder virtuals
(`?p201` / `?p4` / `?p50` / `?p600001` / `?p701` / `?p710` / `?p211@CComponent`); the witness pass derives 165 slot lines from them, 133
conflict: port them onto NUISystem_CComponent.h; 0x0052EEC0 / 0x00531BA0; held 0x00530F30 / 0x00531000 / 0x0054E980; 0x0043F230;
0x0067CF40; scopes 2-4 of BRIEF_DEF19 (Ego_d default path in NUISystem_CScrollingViewport.h, campaign runs 3-5, 0x0062A180).

Worktree HEAD at hand-back e43d3eaaab; landed on 5359bb8e05.
