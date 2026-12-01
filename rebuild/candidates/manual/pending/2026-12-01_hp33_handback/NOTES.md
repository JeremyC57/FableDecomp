# HP33 notes (2026-12-01)

Folder: /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP33 (A below). Lock owner HP33.
Tools: HP31's tools/ copied (agentHP31 -> agentHP33, HP33_TOKEN_, W501_OWNER=HP33), every `cat .git/...` line stripped (no .git read);
tools/witness501s.py is byte-equal to the repo's coordinator/witness501s.py. New: job_s1.sh (screening), job_g1.sh / job_g2.sh / job_g3.sh /
job_g4.sh (gates), job_ng.sh (rewritten for HP33).

## HEAD
Design only until the coordinator's "HEAD moved" (NF562 landed, b235edf632). After it: base headers (work/base_*.h) and all 11 HEAD sources
re-compared with the repo (cmp: equal), the five new macro names grepped (0 hits in rebuild/include, src, tests), overlap checked against
NF563 / NF564 LOCKS / POOL and HOLDS.tsv (none). Tracker base read agree_pdb 32,587 (REPO_STABLE before and after every tracker run).

## Headers (HEADERS.diff: 48 added lines, 0 removed; pin_asserts: 0 pinned; no __asm / naked / _emit)
| header | opt-in (new) | what |
|---|---|---|
| engine/CCombatSequenceBase.h | FABLE_RETAIL_CCOMBATSEQUENCEBASE_ACCESSORS | protected inline GetCreature / GetTarget (const + non-const; FableWin IAE/IBE, one PDB) and PushAction (Ego_r + FableWin, 0x008B0B10) |
| engine/CTCAICreatureWillPowerIndicator.h | FABLE_RETAIL_CTCAICREATUREWILLPOWERINDICATOR_ISPOWEREDUP | inline IsPoweredUp (FableWin), when PASS27 is not defined |
| engine/CTCCombat.h | FABLE_RETAIL_CTCCOMBAT_ISVULNERABLETOUNBLOCKABLEATTACK | IsVulnerableToUnblockableAttack const (Ego_r + FableWin, 0x007331C0) |
| engine/CTCSleep.h | FABLE_RETAIL_CTCSLEEP_SETREADY | NF561's overlay: inline SetIsReadyToSleep (FableWin, one PDB) |
| engine/CEngineInternalPrimitiveGroup.h | FABLE_RETAIL_CENGINEINTERNALPRIMITIVEGROUP_RESETOCCLUSIONINFO (needs the base _RESETOCCLUSIONINFO) | virtual ResetOcclusionInfo(EEngineOcclusionLayer) override (Ego_r + FableWin) |
| engine/CThingCreatureBase.h | FABLE_RETAIL_CTHINGCREATUREBASE_GETCURRENTMESHHEIGHT (when PASS26 is not defined) | GetCurrentMeshHeight declaration alone |
| engine/CTCPerceiveThing.h | FABLE_RETAIL_CTCPERCEIVETHING_FLAT_GETSOUNDRADIUS | flat-branch GetSoundRadius declaration (0x00744440, NF562's landed self) |

Every change is add-only under a new opt-in no landed row defines, so no includer's input changes (RHP14-1 does not arise); equiv proves it.

## Rows (UNITS/hp33_r1, 11 rows, one unit per row in UNITS.tsv)
- **F560-1 IsValid rows (engine form):** 0x00906330, 0x009096E0, 0x00909780, 0x00909830, 0x00909640 onto their `_VIRTUAL_MODEL` headers over
  CCombatSequenceBase.h, with the engine CThing PeekTC / HasTC (FABLE_RETAIL_CTHING_GETTC_EXPANDED, 0x00909A00's macro set) and the shared
  indicator / combat headers; the row-local CThing / CTCWill / CTCCombat_Calls / CCombatSequenceBase_Retail models are gone (the advisor's NF561-2
  reading: a port should not keep PDB-named local models when an engine header serves). Probe 1: variant `return IsPoweredUp()` DIFFER 66v71,
  `if (... && !IsPoweredUp()) return false` DIFFER 72v71, `IsPoweredUp() ? true : false` RELOCATION_MATCH (retail's setne); 0x00906330's first
  compile needed engine/ECombatAbilityDataType.h before CTCCombat.h (C2065), second MATCH. NF560's `c_` drafts (local models kept) are in
  rows/i1 as the unused fallback.
- **0x00909A00 (DEBT NF560-4):** plain include of CCombatSequenceBase.h + the shared indicator header; self unchanged, leaf raw-equal 336,
  strict WARN 2 -> 0; object gains only the NOADDR pick-any ?GetCreature@CCombatSequenceBase@@IBEABVCThingCreatureBase@@XZ.
- **F561-1 0x0092D7C0:** NF561's draft unchanged + HP33's CTCSleep opt-in. Self ?Update@CAIStateGroup_GoToBed@@QAEXXZ -> UAEXXZ.
- **F560-10 0x00BC6130:** first probe RELOCATION_MATCH (72); the base call is CEngineInternalPrimitiveOcclusionBase::ResetOcclusionInfo
  qualified; the stand-in ?ResetOcclusionInfoBase@... line is deleted and the PDB pair added (witness 0x00BC6130).
- **F559-11 / F561-7:** 0x0084D8B0, 0x00661AA0 swap the PASS26 borrow for the dedicated opt-in; objcmp shows every code function byte-equal
  and the DEF / UND symbol sets equal (.drectve equal): PASS26 gated nothing else in those two TUs. (equiv real 0 over the closure shows only
  that no other includer's input changes.)
- **F560-4 0x0089CD70 (ready pending RHP33-2):** NF560's recipe draft with the flat GetSoundRadius declaration; binds ?GetSoundRadius@CTCPerceiveThing@@QBEMXZ (tabled
  under 0x008332E0, 0x00744440's self); the stand-in line (witness 0x0089CD70) deleted. Keeps HEAD's row-local CThing view (NF557-3; DEBT).

## Gates (evidence/g1, evidence/g2; copied into UNITS/hp33_r1/evidence)
- grade_src HEAD v new: all 11 RELOCATION_MATCH both sides, leaf raw-equal (objcmp).
- Strict vland (fresh mirrors inc_head_g / inc_new_g): 10 rows HEADER_POLICY -> RELOCATION_MATCH PASS (WARN 2/1/1/1/1/2/14/4 -> 0); 0x0084D8B0 /
  0x00661AA0 PASS both; 0x0089CD70 HEADER_POLICY both, WARN 1 = 1 (HEAD's local CThing). Non-strict: all PASS both. Not worse.
- pk_all --leaf on every new object: no leafref NEQ; every NEQ / EQ_AMBIG line is HEAD's too (0x0092D7C0 ??_GCAnimFilterBase EQ_AMBIG, leaf n
  reach n, the same line in HEAD's object, pk rerun with the explicit HEAD leaf ?Update@CAIStateGroup_GoToBed@@QAEXXZ: DEBT); gained copies are
  NOADDR leaf n reach n or EQ (R524-1). 0x00909A00 / 0x0092D7C0 have no self_symbols line, so their first HEAD-side grade_src / pk ran with an
  empty leaf; pk_h for both was rerun with the explicit HEAD leaves (the `# leaf` line names them) and the RESULTS old column uses them.
- .drectve: EQUAL HEAD v new on all 11.
- Definer link (EXPECT_link.txt stated first): unit 0 -> 0 duplicates, added 0; control (+ copies of the new 0x00909640 and 0x00BC6130
  objects) exactly the 2 stated NEWDUPs. Second clause (RHP8-6, EXPECT_link2.txt stated first): the gained pick-any symbols looked up as selves in
  the tracker rec: 0x004CC340 (IS_THING_ALIVE<CIntelligentPointer<CThing>>, gained by 0x0092D7C0) and 0x00410DE0 (bitset<276>::test, gained by
  the engine-form rows); their HEAD objects added to both sets: 0 -> 0, added 0; control (+ new 0x00909640 copy) exactly 1 NEWDUP as stated.
- New-spelling census: no landed source defines any new self; none is in self_symbols or the table.
- ??_7: only 0x0092D7C0 defines vftables (CAnimFilterAnyGroup, CAnimFilterBase) both sides. HEAD's slot order was [??_E, v01, v02]; the new
  object's is retail's exactly (rtti-vtables-full: 0x0127261C = 0x00834CC0 / 0x008350D0 / 0x00834CD0; 0x0122FFCC = purecall, purecall,
  0x0041CCE4) and equals the form five landed engine-header definers already emit (0x008A8C60, 0x0090D030, 0x0092DA20, 0x00938380,
  0x009392A0; census of 15 definers, evidence g3 via work/slots_cen_af.log), so no new ??_7 form enters the link. No planted RHP10-7 control was
  run (the form already exists in landed objects).
- Slot derive (witness501s slots_obj + derive): 0x0092D7C0's new slots: ??R -> 0x00834CC0 tabled; Clone -> 0x008350D0 missing, self, agree_pdb:
  ADDED (TABLE_CHANGES); ??_ECAnimFilterAnyGroup -> 0x00834CD0 missing, target rtti_conflict (self ??_GCAnimFilterBase): NOT added (R527-1),
  NAME_FIXES. Emitters of the unit's classes (0x008B55D0 ... 0x006E7740, 9 HEAD objects): their row-local vftables have no slot naming a unit row;
  their 21 missing pairs are pre-existing (v00 stand-ins / CScriptThing slots), untouched by this unit (evidence/g2/slots).
- Callee check (evidence/g1/callee_pairs.txt; target self / status from the unit run's rec, R507-4): changed pairs only 0x00BC6130 (-> 0x00B90390's self, added), 0x0089CD70 (-> 0x00744440's self,
  tabled), 0x0092D7C0 (PlayAnimation ctor PAV -> AAV, the PDB spelling tabled under 0x00842DB0; 0x008424F0's self is still PAV: HP31-2, NAME_FIXES).
- Table: UNITS/hp33_r1/TABLE_CHANGES.tsv (2 deletes, 2 adds), apply_table --dry: misses 0, multi-target 21 = 21. HAND: none.
- equiv_check over the includer closures (1,826 rows: 371 for the six small headers + 1,455 CThingCreatureBase-only in 4 shards): real 0
  differing; token 1,763 flagged; the 63 unflagged rows (8 CCombatSequenceBase, 1 CTCPerceiveThing, 54 CThingCreatureBase) are NOT_INCLUDED
  in both source and test under gcc cpp -H (conditional hclosure path; evidence/g2/noflag).
- Tracker (base_r1 v u_r1b, catalog line first, the Clone add included): agree_pdb 32,587 -> 32,596 (+9: the 8 respelled selves + 0x00B90390
  SPLIT_CLOSED), 0x00744440 SPLIT_NARROWED 3 -> 2, 0x008350D0 witness only, **0 NEW_SPLIT**. Stated expectation (EXPECT_trk.txt) met except the
  HEAD status label (rtti_identified, stated as stand-in).
- name_gate HEAD v new: every row better or equal (0x00BC6130 FAIL 8 -> PASS; IsValid rows 6/7 -> 1, the callee 0x004365B0 split_unknown).
- R484-1 (layout gate) covers adding `virtual` to a self in the row's own model; these rows move onto engine headers (no row-local self class),
  so it does not arise.
- Hash-keyed lists: 0 hits for all 11. T3: no line names a landed row (nf311 line 1260 names 0x0089C560, held: not pulled).

## Includer rows per header (for regating naming drafts after a header landing): evidence/includers/<Header>.txt
CCombatSequenceBase 198, CTCAICreatureWillPowerIndicator 4, CTCCombat 79, CTCSleep 7, CEngineInternalPrimitiveGroup 3, CTCPerceiveThing 91,
CThingCreatureBase 1,544 (hclosure supersets; real equiv shows none changes input).

## Follow-ups
- F-HP33-1: 0x00909BA0 / 0x009064B0 need engine CCountedPointer<CCombatActionBase> with a declaration-only Reset (a dedicated opt-in, not the
  CAMERA_DECL borrow) and the PDB ctor spellings (..@AAVCThingCreatureBase@@0@Z, with CThingCreatureBase complete); DiagonalStrafeBL / BR need
  table lines (RHP33-1).
- 0x0089C560 rides F562-1 with 0x007712F0's port (stand-in CWorld::GetFrame callee too).
- 0x00834CD0 self respell to ??_GCAnimFilterAnyGroup, then the ??_E slot pair from 0x0092D7C0's ??_7 can be added.
- 0x0089CD70: move onto engine CThing (drop CThingNative / the CVectorMap specialization).
- Not reached: F559-6, F559-10, F561-2, the rest of HEADER_QUEUE, F563-2 / F563-3 / F563-5.

## Departures
- job_ng.sh was started once with a shell `&` instead of the tool's run_in_background (a slip; it ran to completion under its own timeouts, and
  no other compile ran beside it). Otherwise: no git, no .git read, no rm, no sleep, nothing written outside A, every grade under timeout 900,
  one heavy job at a time.

## Resume (coordinator, 2026-12-01): locks released, R484-1 layout gate
- All 11 landing-row locks released (LOCKS.txt). Nothing else in UNITS/hp33_r1 changed.
- R484-1 layout gate (NF556: not waivable; missing from the brief tail): evidence/layout/LAYMOVE.tsv + CHECK.txt (tools/laymove_hp33.py, NF560's
  laymove548 with per-side include trees). 35 member pairs over the eight rows that dropped row-local models (0x00906330, 0x009096E0, 0x00909780,
  0x00909830, 0x00909640, 0x00909A00, 0x0092D7C0, 0x00BC6130): 35 SAME_OFFSET, 0 CHECK / DIFF. No row held. (The earlier NOTES line saying R484-1
  does not arise is superseded: the gate was run.)
