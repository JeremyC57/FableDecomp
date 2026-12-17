# Agent C (PLAN5 lane C) pause state, round 9, 2026-12-17

Round-8 note: PAUSE_STATE_round8.md (earlier: _round7.._round1). Owner rule: agents never commit or push; kits go to $S/p4c/kits/<KIT>/ + SendMessage "main".
Round-9 scripts: gate9.sh / dry9.sh / dry_check9.sh / reset9.sh (worktree $S/wt_p4c9, removed at pause; recreate with
`git -C /home/user/FableDecomp worktree add --detach $S/wt_p4c9 origin/FullDecomp`; round 10: sed s/wt_p4c9/wt_p4c10/ and 9->10 in script names).
Work dir $S/p4c/dm3:
- cc.sh / cmp.sh / chg.py / dis.sh (wt_p4c9 paths)
- selfchk.sh OLD NEW: every NEW COMDAT that is a landed row's Leaf. Run it before a gate; that is the step-5 strong-definition stop.
- hw.py FILES: gained / lost SHARED_HEADER_AVAILABLE warnings against HEAD (run in the worktree)
- xform.py RECS: the GetDef_<addr> -> GetDef<T> self respell (DM_1's)
- build.sh: respell_batch prep / build --headers on DM3.tsv + edits.patch
- subdef_survey.tsv: the GetSubDef group binders, BODY (stand-in body) or DECL
- allc.tsv: every lane-C assign record

## Round 9 kits
| kit | base gated | rows | moves | status |
|---|---|---|---|---|
| P5C_DM_3 | 901e83c50f | 8 (3 self + 5 binders) | 5 split_fixable -> agree_pdb (006b2660 007c3a60 009acca0 009ad2e0 009ad410) | handed to coordinator |

## Queue (next)
1. CDefinitionManager unit: every item left needs a caller port (engine/CDefPointer.h + CGameDefinitionManager.h, probe first):
   - 0083cfa0 (0083cc10: local CCharString operator== model)
   - 007cd760 (008e6690: FindDef stand-in, already on engine/CThing.h; the likeliest next)
   - 0078b230 (008c0900)
   - 0056d0c0 (0069a010 / 0069a1a0 / 00698e40)
   - 00cde280 (00ec2240: local CCharString layout)
   - 005c0c99 (005c024a, size TU)
   - 009adae0 (009ae150: the dtor clash with 0x0048550C)
   - the DM_2 leftovers
2. GetSubDef<>() group (37): nearly every binder has a stand-in body (subdef_survey.tsv), so each needs a port.
   - The header body needs T::StatGetTypeName, so each needs the engine T header.
   - Homes at odd addresses are size TUs.
   - DECL-only binders: 005d9430 (005da180) and 0079c240 (0079c4b0).
3. 00bfd290: an add-only TesselatePatch declaration in engine/CEngineWaterBackgroundSubPatch.h, then the self is defined on the class itself (1 move); needs a unit kit.
4. Class units by size: NCreatureMode 32, CThingCreatureBase 25, CTCHeroStats 25, CUserProfileManager 23, CThing 22, CBankFile 22, ...
   Then _$E2 (61, D1) and C3 / C1 / D3.

## Lessons (round 9)
- A by-name caller that keeps the header's GETDEF_NAME_BODY without PASS26 + REREAD (006b1d30) emits a differing copy once the home is respelt.
  - The gate's step 5 names it.
  - Add both opt-ins and probe the copy against the respelt home (n_<home>.obj).
- Converting a row-local non-template CDefPointer to the template can emit an out-of-line dtor whose name is a landed self (0x0048550C), which clashes.
- A local `class CDefinitionManager` added where the row had none gains SHARED_HEADER_AVAILABLE; use the engine headers instead.
  - Needed opt-ins: CCHARSTRING, CDEFSTRINGTABLE, DEF_CLASS_BASE, CRESOURCELIST, CRESOURCE, CDEFINITIONMANAGER, CGAMEDEFINITIONMANAGER.
  - Without CDEFINITIONMANAGER the compile hung for 400 s.
- The fallback (non-retail) CDefinitionManager class lacks most members: an add-only #ifdef opt-in there costs no includers.
- A row with no census entry: run heap2/drv.py 0 1 <rows> on a clean HEAD, then symlink the entry into heap2/mirror.
- Disk: / hit 0 free; keep gate dirs deleted after the log is copied.
