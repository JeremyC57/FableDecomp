# Kit P3_CLK_1: NUISystem::CClickable OnLeftUnclicked / OnLeftClicked and NUISystem::CHoverable::IsHovered onto the shared header

PLAN6 producer P3 (lane B), class units NUISystem::CHoverable and NUISystem::CClickable (queue/P3.tsv lines 12 and 17), one header:
engine/NUISystem_CClickable.h (the real CHoverable / CClickable classes on CChangingStateComponent). The committed hport first pass
ported none of the unit's rows (binder rows reserved by other producers, `touches_several_rows`, or a compile error on the old model's
StopObservingEvent name), so the three rows are hand ports, proven and assembled by `respell_batch.py prep / build --headers`.
Kit input: `logs/P3_CLK_1.tsv`. Edits: `logs/edits.patch`. No shared header changes.
Built at 3648b8be8d: 3 rows proven (1 objeq_rename, 2 leafeq), 3 self respells, 1 table line, 0 left; tracker check matches (2 moves).
Gated at 43de0e9417 (gd_gate BASE 43de0e9417): `KIT_P3_CLK_1_GATES_PASS`, 94 s (`logs/gate_P3_CLK_1.log`).

## Rows
- **0x0055ACF0 NUISystem::CClickable::OnLeftUnclicked** (vtable 0x0124BD2C slot 147). Was `?OnLeftUnclicked@CClickable_Retail@@QAEXXZ`
  on a row-local model. Now `void CClickable::OnLeftUnclicked()` on the header: ChangeState(StateBeforeLeftClicked) (slot 48),
  IgnoreEvent(UI_EVENT_LEFT_MOUSE_RELEASE) (CObserver slot 4 on the +4 subobject; the old model called that slot StopObservingEvent, the
  header's CObserver names it IgnoreEvent, as both PDBs), ExecuteActions(PActionsOnLeftUnclicked) (slot 131). Object equal except the self.
- **0x0055AF60 NUISystem::CClickable::OnLeftClicked** (slot 146). Was `?OnLeftClicked@CClickable_Retail@@QAEXXZ`. Now on the header and
  engine/NUISystem_CUIDef.h with the prelude of the landed sibling CClickable::GetDataFromDef 0x0055B040:
  StateBeforeLeftClicked = TargetState (the CChangingStateComponent word at +0x148; landed 0x0052C780 / 0x0052C8B0 read the same member by
  that name), ChangeState(LoadAndReturnDef()->LeftClickedState) (CUIDef +0x20c; the CDefPointer temporary dies at the end of the statement),
  ExecuteActions(PActionsOnLeftClicked), ObserveEvent(UI_EVENT_LEFT_MOUSE_RELEASE). Leaf equal (LEAFEQ.tsv). The four
  CDefPointer<const CUIDef> COMDATs the new object emits (Get, Release, destructor, operator->) are comdat_cmp IDENTICAL to 0x0055B040's.
  No move: its other binder, the parked forwarder 0x00557850 (ForwardTarget_0055af60), stays (see Not in this kit).
- **0x0055B8F0 NUISystem::CHoverable::IsHovered(C2DBoxI&) const** (slot 142 of 0x0124BFB4 and of every derived component vtable). Was the
  non-virtual `?IsHovered@CHoverable@NUISystem@@QBE_NAAUC2DBoxI@2@@Z` on a local class derived from the flat engine/CHoverable.h, calling
  slots through member-pointer unions. Now the header's protected virtual: GetTargetRelativeRenderPosition / GetTargetRelativeRenderZoom
  (slots 122 / 123) and GetBoundingBox (slot 24) by value, engine/C2DBoxF.h (FABLE_RETAIL_C2DBOXF), engine/C2DBoxI.h. Leaf equal (LEAFEQ.tsv).

## Names and evidence
All three spellings are in Ego_r.pdb and FableWin.pdb (DECISIONS.tsv, basis pdb, plan5 decisions_check --pending passes); each address is
in the class's primary vtable at the slot named above (object locator offset 0, RTTI .?AVCClickable@NUISystem@@ / .?AVCHoverable@NUISystem@@).
The tests are standalone replicas that do not include the sources; they are unchanged.

## Tracker moves (EXPECTED_MOVES.tsv, the build's tracker check matches)
2: 0x0055ACF0 split_fixable -> agree_pdb, 0x0055B8F0 agree_unverified -> agree_pdb. TABLE_CHANGES.tsv: 1 add (the IsHovered PDB spelling at 0x0055B8F0).

## Not in this kit
- 0x00557850 NUISystem::CKeyRedefiner::OnLeftClicked (Ego_r + FableWin ?OnLeftClicked@CKeyRedefiner@NUISystem@@MAEXXZ, vtable 0x0124ADBC
  slot 146, a jmp to 0x0055AF60): ported and proven by the P3_NUIFWD forwarder recipe with a guarded opt-in in engine/NUISystem_CKeyRedefiner.h,
  but the address is a parked plan5 record (D6_shared_other) that no producer owns, so reserved.py refuses it. With it 0x0055AF60 moves too.
- 0x0055B9A0 / 0x0055BDE0 (binders 0x0055AEF0 / 0x0055AF30, CODEX D13), 0x0055AC90 (binder 0x0055A3D0, CODEX C10), 0x0055BC30 (binder
  0x0055C4A0, P2): binder rows reserved by other producers.
- The CHoverable / CClickable vftable records and 0x0055BB40 / 0x013B8AD4: data records or no two-source name yet.

## Landing
- Queue subject: land: P3_CLK_1, NUISystem::CClickable OnLeftUnclicked and OnLeftClicked and NUISystem::CHoverable::IsHovered move onto engine/NUISystem_CClickable.h under their PDB names, 3 rows, 2 tracker moves (PLAN6 kit P3_CLK_1)
- Body: Three NUISystem rows sat on row-local models under stand-in names (CClickable_Retail, a non-virtual IsHovered). Each now defines the PDB member of the shared CHoverable / CClickable header; OnLeftUnclicked is object-equal except the self, OnLeftClicked and IsHovered are leaf-equal. Built at 3648b8be8d: 0x0055ACF0 split_fixable -> agree_pdb, 0x0055B8F0 agree_unverified -> agree_pdb.
