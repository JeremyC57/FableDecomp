# run lstpb (agent DEF71, 2026-12-09): 0x007C5080 list<CIntelligentPointer<CThingCreatureBase>>::push_back self U?$allocator -> V?$allocator (queue line acctB_b13b1) -- land_check holds it on T3 acctB_b13b1

**Needs the coordinator: T3 `acctB_b13b1 0x007C5080` (pick-any debt of B's row 0x007C5110) names this row and this run does NOT resolve it (T3_PULL is empty), so land_check pre stops
(`007c5080 T3 acctB_b13b1`; kept log). The rest passes with REL=acctB_b13b1. The run only fixes the name half of that line.**

HAND_TABLE_CHANGES and TABLE_CHANGES are empty (the table already binds the V spelling here, witness 007c4430). No header, relabel, catalog or test change. SELF_SYMBOLS: 1 line (none at HEAD).
Row (rowchk: UNMATCHED 0, acctB rows.txt 0, no open claim; T3 as above): 007c5080, an A row.
RESULTS old -> new: `?push_back@?$list@V?$CIntelligentPointer@VCThingCreatureBase@@@@U?$allocator@...` -> `...@@@@V?$allocator@V?$CIntelligentPointer@VCThingCreatureBase@@@@@std@@@std@@QAEXABV?$CIntelligentPointer@VCThingCreatureBase@@@@@Z`.
One-word source change: the row-local `std::allocator` model is a class (was a struct). Bytes unchanged. The list model stays row-local.

## Evidence
- FableWin.pdb 0x02714F50 (**one PDB**) spells V?$allocator; STLport 4.6's allocator is a class; the table line and the landed caller 0x007C4430 agree.

## Not done (debt)
- The pick-any debt itself: B's 0x007C5110 emits a push_back copy from stlport/fable_containers.h that is NEQ here by register choice. A header port of this owner row (which would show the
  opt-in set that reproduces retail from the shared list) was not tried.

## Gates (evidence/)
- Non-strict RELOCATION_MATCH PASS at head, new, after; strict HEADER_POLICY as at head. relsym 0 problems; pk 2 EQ / 9 NOADDR as at head (one reach-only NEQ debt at 0x004D6915 is in HEAD too);
  postsim 0 holds; purity genuine; passchk 0 bad; ppcheck same; vtgate2 OK; witness 0 missing pairs.
- Tracker (main): 007c5080 split_fixable -> agree_pdb.
