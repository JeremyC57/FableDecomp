# run tag2 (agent DEF70, 2026-12-09): header ports of 0x008138E0 / 0x00934100 / 0x00934120 onto engine/CTCCreatureGroupTag.h (DEF68 debt)

HAND_TABLE_CHANGES is empty. No self, table, header, relabel, catalog, T3, test or descriptive change: three source re-ports, selves and bytes unchanged.
Base wt_T1B2 at 1778ef2e76. Rows (rowchk 2026-12-09: UNMATCHED 0, B pools 0, acctB rows.txt 0, T3 none, no claim): 008138e0 00934100 00934120.

| row | self (unchanged) | what |
|---|---|---|
| 0x008138E0 | `?GetTagger@CTCCreatureGroupTag@@QBEPBVCThingAICreature@@XZ` | row-local group / map / node models -> engine/CTCCreatureGroupTag.h (FABLE_RETAIL_KID_EVADE_PASS23) over engine/CTCCreatureGroup.h (std::map Members) and engine/CGroupMemberData.h. `Members.find(TaggerUID)` is the STLport const find (FABLE_RETAIL_STLP_TREE_CONSTFIND_TEMPLATE_BODY), so the call relocates to the STLport `??$_M_find@_K@?$_Rb_tree@_KU?$pair@$$CB_KVCGroupMemberData@@...ABE...` already bound at 0x00812790 (witness 00813010); the const_cast and the made-up `?find@CGroupMemberMap@@` reference are gone from this row |
| 0x00934100 | `?IsStillValid@CAIStateGroup_MinionKidGroupTag@@UBE_NXZ` | the row-local one-member CTCCreatureGroupTag -> the header class (define set of the landed sibling 0x00934410) |
| 0x00934120 | `?OnActivate@CAIStateGroup_MinionKidGroupTag@@UAEXXZ` | full re-port: the row-local CAIStateGroupBase / CAIBrain / CTCCreatureModeManager / CTCCreatureGroupTag / state-group models -> the shared headers (+ engine/CTCCreatureModeManager.h, FABLE_RETAIL_CTCCREATUREMODEMANAGER for AddMode). The slot-31 (+0x7c) call is written `PTCGroupTag->ActivateMember(&GetCreature())` |

## Evidence / inference
- Slot 31 = `CTCCreatureGroup::ActivateMember(const CThingAICreature*)`: the header's virtual order (AddNewMember, RemoveMember, DeactivateMember, ActivateMember after the
  CTCBase slots) puts it at +0x7c, and the compiled row is byte-equal there (AddNewMember gives +0x70: 1 byte off). Ego_r.pdb 0x0080CDC0 / FableWin.pdb 0x02659660 carry
  `?ActivateMember@CTCCreatureGroup@@UAE_NPBVCThingAICreature@@@Z`. The old row called it "AddPlayer" (made-up, comment / local model only; no table line).
  Inferred, not proven: that retail's source wrote the call on `PTCGroupTag` directly rather than through `GetTCGroupTag()`; both give the same bytes in principle (only the first was compiled).
- The two made-up lines at 0x00812790 (`?find@CMemberMap@@...` witness 00812e20, `?find@CGroupMemberMap@@...` witness 00812f70) are other rows' binders: untouched (debt).

## Gates (evidence/)
- Non-strict 3 x RELOCATION_MATCH PASS at head, new, after. Strict: all three HEADER_POLICY -> RELOCATION_MATCH PASS (9 SHARED_HEADER_AVAILABLE warnings gone).
- relsym 0 problems; pk (main tables + run) 0 NEQ: 008138e0 3 EQ (the `_M_find` pick-any copy EQ at 0x00812790), 00934120 3 EQ; postsim 0 holds (gained copies are
  NOADDR header inlines); purity genuine x3; passchk 0 bad; ppcheck 3 same; vtgate2 / vtmi OK; land_check pre PASS, rest PASS; witness 0 missing pairs, 0 add lines.
- Tracker (main, fresh before): 0 moves (EXPECTED_MOVES.tsv header-only). 0x00812790 stays split (the two other rows' made-up finds).
- Tests unchanged (self-contained models of the old bodies; as F-DEF69-5).
