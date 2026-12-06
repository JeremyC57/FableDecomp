# runs/uFE (agent BEH30, 2026-12-06): 0x00957B80 is CAIStateGroupBehaviourBase::UpdateFocusAttentionOnThingEmote -- READY (stands on HEAD alone)

HEAD's row: `?IsRunnable@CAIStateGroup_HandyMan_Methods@@QAE_NXZ` (catalog CAIStateGroup_HandyMan::IsRunnable), binding the free stand-ins
`?helper_91a6f0_009578a0@@YI_NPAVCAIStateGroup_HandyMan@@@Z` / `?tail_91b010_00957a20@@YI_NPAVCAIStateGroup_HandyMan@@@Z` (no table lines: NF501 gap).
It is not HandyMan::IsRunnable (slot 11 of the HandyMan vtable is 0x0091B170, the same `call ; test ; je ; jmp` shape over the HandyMan TU's own callees 0x0091A6F0 / 0x0091B010 (objdump)).

Name evidence: Ego_r.pdb 0x0097C790 + FableWin.pdb 0x02C03EE0 `?UpdateFocusAttentionOnThingEmote@CAIStateGroupBehaviourBase@@IAE_NXZ`; Ego_r's
address order equals retail's for the whole run (UpdateFocusAttentionOnThingActive 0x0097C430 / 0x009578A0, Initialise 0x0097C500 / 0x00957940,
UpdateEmote 0x0097C610 / 0x00957A20, this 0x0097C790 / 0x00957B80, CAIStateGroup_MinionBehaviourCrowdBase::Initialise 0x0097C7B0 / 0x00957BB0,
Cleanup 0x0097C7F0 / 0x00957BE0), and the body calls exactly the two landed siblings (Active, then a tail jump to UpdateEmote). No code or data
in retail references 0x00957B80 (byte scan: no rel32, no absolute pointer), so there is no caller to cross-check.

| address | self (old -> new) | grade |
|---|---|---|
| 0x00957B80 | `?IsRunnable@CAIStateGroup_HandyMan_Methods@@QAE_NXZ` -> `?UpdateFocusAttentionOnThingEmote@CAIStateGroupBehaviourBase@@IAE_NXZ` | RELOCATION_MATCH PASS, strict headers + strict leaf (first compile EQ) |

relabel.tsv: CAIStateGroup_HandyMan::IsRunnable -> CAIStateGroupBehaviourBase::UpdateFocusAttentionOnThingEmote (vland's STANDIN_LEAF WARN is that
catalog name). Test: HEAD's (`PASS_00957b80`, the registered PassPattern).
Header (in BEH29's set, not in BRIEF_DEF24's): engine/CAIStateGroupBehaviourBase.h add-only
`FABLE_RETAIL_CAISTATEGROUPBEHAVIOURBASE_UPDATEFOCUSATTENTIONONTHINGEMOTE` (protected declaration after BEH29's `_UPDATEEMOTE`; every assert already
pinned). hdrcheck2: default / `_UPDATEEMOTE` / base `=same`. Includer proof: 7 includers, 7 SAME. pk 0 NEQ; GATE2 OK; land_check pre (no-claim) PASS.
Tables: no TABLE_CHANGES (the two stand-ins never had lines). DERIVED_TABLE_CHANGES: add
`?UpdateFocusAttentionOnThingActive@CAIStateGroupBehaviourBase@@IAE_NXZ -> 0x009578A0` (witness 0x00957B80; no landed row binds it yet).
EXPECTED_MOVES: 0x00957B80 standin -> agree_pdb.
