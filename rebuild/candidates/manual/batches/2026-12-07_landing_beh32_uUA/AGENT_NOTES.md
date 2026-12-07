# Agent BEH32 (2026-12-06): behaviour lane after BEH31 (worktree wt_BEH32 = HEAD ab10da5cb4)

Tools: BEH31's tools/ copied, repointed to agentBEH32 / wt_BEH32, claim tag BEH32; new: tools/ifln.py (#if stack by line), tools/dd.sh
(normalized instruction diff of a /O2 compile vs retail). git: none run; naming_status ran with the `nogit` shim; lcnc.sh drops the shim only for
land_check's own read-only `git show`. Every compile / grade / land_check / tracker call waited on $S/LANDING_IN_PROGRESS (DEF26's 23:54
landing held my uCM grade ~10 min). Base check after that landing (read-only cmp with /home/user/FableDecomp): every orig/ source, HEAD test,
touched header base and the five deleted table lines are unchanged in main.

## Landing order (all three stand on HEAD alone; disjoint rows and headers)
1. **runs/uUA** (ACCEPT x6) -- the UpdateAction access rename unit (R522-7 in place on 0x006643C0 self + 0x0082FD90 / 0x006AD9D0 / 0x006644F0),
   0x00834760 ported (GetWorld + CWorld slot 8), 0x006A4D10 stand-in -> PeekLastPos. Add-only opt-ins in CThingCreatureBase.h, CThingAICreature.h,
   CThingPhysical.h. TABLE_CHANGES 2 deletes; DERIVED 1 add; relabel 0x006A4D10. Moves: 0x004C7AA0, 0x006643C0, 0x006A4D10 -> agree_pdb.
   Hand step (RULINGS_NEEDED line 1): land_check holds 0x006644F0 on T3 nf310 (line 1016, which is about binder 0x008C2810, not this change): acknowledge with
   `T3PORT=006644f0:nf310` (my pre used it); the nf310 line stays OPEN.
2. **runs/uCM** (ACCEPT x3) -- T3 nf305: 0x008B0610 and 0x00856B10 ported + respelt, 0x0093E2D0 rebound in place (R522-7). No header change.
   TABLE_CHANGES 3 deletes. Moves: 0x00661ED0, 0x00856B10, 0x008B0610 -> agree_pdb. Hand step: close T3 nf305 (T3_PORTED.tsv); pre used
   `T3PORT="008b0610:nf305 0093e2d0:nf305 00856b10:nf305"`.
3. **runs/uSW** (ACCEPT x2) -- 0x0083C800 / 0x0083CA90 CThingSwitch.h ports (retire BEH29 uSB's R522-7 debt). No header change, no table
   change, no move.
Every run: land_check pre (no-claim copy) PASS; pk 0 NEQ gained (HEAD objects graded for uUA / uCM give the same EQ/NEQ/NOADDR); GATE2 OK on
every row except 0x0093E2D0 (its local ??_7CIntelligentPointer@@6B@, BAD at HEAD too). No gained NEQ copy, so no symeq list was needed.

## T3 lines a run ports
- nf305 (0x00661ED0, line 907): uCM handles all three binders -> close when uCM lands.
- nf310 line 1016 (0x006644F0): NOT ported; uUA only touches 0x006644F0's UpdateAction call. Stays open.

## Headers (uUA only; add-only, declarations only, all in BEH's engine/CThing*.h set, none in BRIEF_DEF26's set)
- CThingCreatureBase.h `FABLE_RETAIL_CTHINGCREATUREBASE_UPDATEACTION` (protected UpdateAction 0x006643C0, Ego_r + FableWin IAE).
- CThingAICreature.h `FABLE_RETAIL_CTHINGAICREATURE_WORLDUPDATE` (WorldUpdate UAE_NXZ 0x00834760; protected UpdateMovement IAEXM@Z 0x008326A0).
- CThingPhysical.h `FABLE_RETAIL_CTHINGPHYSICAL_PEEKLASTPOS` (PeekLastPos 0x006A4D10).
hdrcheck2: default + 187 pre-existing macro checks `=same`. Includer proof: 2,100 / 2,100 SAME. Unified diffs: runs/uUA/logs/*.h.diff.
Reused read-only: CTCWeaponTrail.h `_UPDATEWEAPONTRAILS`, C2DBoxF.h `_CONTAINSPOINT_INLINE`, CThing.h `_GETTC_EXPANDED` / `_MANAGERACCESS` /
`_STATEACCESS`, CCombatActionBase.h full branch (gate FABLE_RETAIL_KRAKEN_ROAR, as the CCreatureAction_* headers document), CWorld.h,
CTCPhysicsBase.h `_LASTPOSITION`, CCombatSequenceBase.h, CCombatManager.h, CPlayer(Manager).h, CTCEntityEvents.h, NEntityEvents_CEventTriggered.h.

## Recipe notes
- verify_and_land: after a DIFFER the row's `<addr>.obj` in the lvw dir is the LAST pragma / flag sweep compile (often /Od), not the /O2 one.
  Diff a DIFFER with your own /O2 compile (tools/clc.sh + tools/dd.sh), never the lvw object.
- FABLE_RETAIL_CTCWEAPONTRAIL_UPDATE switches CThing.h HasTC to the materialised form (`shr ; and cl,1 ; mov [esp+..],cl`); a caller that only
  needs UpdateWeaponTrails uses `_UPDATEWEAPONTRAILS` and gets retail's in-place `test ah,10h`.
- A reference member (CCombatSequenceBase::Creature) read after a virtual call: VC7.1 hoists the load above the call into edi when it is used
  twice in one expression; evaluating the virtual call into a local first gives retail's post-call load into ecx (0x008B0610).
- 0x006A4D10 is the PeekPos 0x006A4D00 twin (OldPosition +0x18 via CTCPhysicsBase GetLastPosition).
- Caller completeness for an access rename: tools/callers.py (rel32 call/jmp) + an absolute-reference scan; 0x006643C0 has exactly 4 call
  sites, all in uUA.

RULINGS_NEEDED.tsv: 2 (the nf310 skip for uUA's 0x006644F0, default skip / line open; closing nf305 with 0x0093E2D0 in place, default close).
ppcheck: not applicable (no new Alloc row; every row is a landed row re-landed). The DERIVED witness 006644f0 is my reading of witness501s.py's
sorted order; any of the four binders gives the same move.
0x006A4D10 (uUA) is outside the brief and separable (row, test, relabel, one move); the CThingPhysical.h opt-in stays either way.
NAME_FIXES.tsv: 7 lines (6 done in these runs, 1 lead carried from BEH31). DESCRIPTIVE_NAMES.tsv / HEADER_REQUESTS.tsv: none.
HELD.tsv: not started for context: 0x0074BAA0, 0x00849700 / 0x00849380, the 61 pool rows; full ports of the in-place R522-7 rows (debt).
