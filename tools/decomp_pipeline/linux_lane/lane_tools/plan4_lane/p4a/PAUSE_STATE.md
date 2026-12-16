# PLAN4 agent A: state, round 8 (2026-12-16; paused between kits for context)

S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad. Lane: $S/p4a. Earlier rounds: PAUSE_STATE_round7.md .. _round2.
Worktree wt_p4a8 removed at handback. To resume: `git -C /home/user/FableDecomp fetch origin FullDecomp; git -C /home/user/FableDecomp worktree add
--detach $S/wt_p4a9 origin/FullDecomp`, then `sed s/wt_p4a8/wt_p4a9/` on gate8.sh -> gate9.sh, vft2/env8.sh -> env9.sh, c7a/cmpall.sh (sources env8),
c7/*.py (W default).

## Committed this round
| kit | commit | gate | tracker moves | state |
|---|---|---|---|---|
| P4A_C7A | a3e31c6dff | PASS on 9450fae584 (run 3) | 10 (9 split_unknown -> agree_pdb, 1 -> agree_descriptive) | committed; reported to main; the coordinator lands it |

- R11 dry-run answer: tier B alone + DESCRIPTIVE add (basis `one-source:pdb-object-order`) reads `agree_descriptive` (counted apart), so 0x009FD8D0 landed in C7A.
- Gate lessons (both fixed in c7a/stage.py): binders need LEAFEQ map_old/map_new = the changed callee (rows.tsv columns 5/6), and step 3b text-scans
  tests: standalone fixture tests that name the old Class::member need RESIDUAL_OK lines (cfg/<kit>/residual_ok.tsv).
- Lane kit copy: `P4A_C7A/`; logs g_c7a_{1,2,3}.log, dry_c7a{1,2}.log, dry/c7a{1,2}/tracker_dry.txt.

## Tooling (c7a/)
- `stage.py WT KD KIT CFGDIR` (generic): CFGDIR has rows.tsv (addr relpath old_leaf new_leaf [map_old map_new]), extra.tsv (repo_path new_basename,
  for headers/tests), tables.tsv, t3.tsv, desc.tsv, residual_ok.tsv, hdr_as_head.txt, EXPECTED_MOVES.tsv. Grades come from HEAD self_symbols, else reloc_audit.
- `cmpall.sh LIST` (lines `addr old new`): compiles HEAD and c7a/new/<file>, leaf EQ + reloc diff + vtgate2 + symbol diffs. Ports live in c7a/new/.
- Dry run: kit inside the worktree, `export S DRYREC="addrs"; bash $S/p4a/dry/dry_check.sh KD OUT`; reset the tree after.

## C7 two-source rows left (30 lines of c7/C7A_TWO_SOURCE.tsv) and their triage
Unopened (count as unopened, not failed). Cheapest first:
- 0x007EDB80 IsWallMountTargeted -> IBE_NABVCThing (protected const); binders 0x007EDBE0 (already QBE_NABV) and 0x007EDCD0 (stand-in vfunc_32 on a
  local CThingCreatureBase unrelated to CThing: needs a cast to pass const CThing&).
- 0x0075D940 GetOwnerBuilding -> ABE_NPAPBVCThingBuilding; binder 0x0075DAA0 carries a same-TU noinline copy of the body: the new self gets two
  definers (6b comdat_cmp must read IDENTICAL).
- 0x009E4AE0 DriveExists `_W`: check the row's catalog flags for /Zc:wchar_t first.
- 0x007DFF90 StartTeleporting -> AAEXAAVCThingPlayerCreature; binders 0x007DF6A0 (other class: friend) and 0x007E00D0; the self file has no
  CThingPlayerCreature model.
- 0x00B842D0 / 0x00B84320 / 0x00B84400 (one binder 0x00B849F0, plus 0x00B847B0 for DeleteList): the hints take
  `const CArray<CSortElement>&` (nested CSortElement) and ERenderPassType; the binder's CSubList would change SortList's spelling too: needs a model
  port of CSubList onto CArray<CSortElement> (engine/CEngineSubPrimitiveRenderer.h has CSortElement / CSubPrimitiveList).
- Header-claim rows (self is a stand-in class or free function; the real class has a shared header with no declaration): 0x00993F60 (A;
  CDataOutputStream_Methods; binder 0x009FD1E0 uses a 16-byte SPixelFormat, CPixelFormat is 4 bytes), 0x009F16F0 (CGameEventPackageSet.h has no
  AddPackage: guarded add-only declaration, claim), 0x00BAA6A0, 0x00A77540, 0x00B4A670 (free stand-in), 0x00BF67F0 (A; Native::Tree, the most
  expensive), 0x00929F70 / 0x0092A0C0 / 0x0092A220 (Methods stand-ins), 0x00669230 (CClass_00669230), 0x007F77C0 (CAT_BanditAlly stand-in).
- Harder: 0x0074E240 / 0x007F59C0 (VSLOT, virtual: emitters change), 0x00936070 (template), 0x009BADA0 (template binders), 0x008440C0 (ctor, enum),
  0x00A5EC40 (private ctor, friend CPixelShader), 0x00BE3910, 0x0055BB40 (protected static fastcall, C2DBoxI scope).
- 0x00A3A7F0 (A; self is CCompressorZlib_Retail): the `_Retail` family is held (nf293): leave it.
- 0x008CCBD0 stays out; the SetFogColour trio is on T3 (C7A).

## Exact next step
1. P4A_C7B: port the cheap rows above (0x007EDB80, 0x0075D940, 0x009E4AE0 after the flag check, 0x007DFF90), and batch the header claims
   (CGameEventPackageSet.h, CDataOutputStream.h, ...) to the coordinator first. If C7B would move under 5, say so and go to P4A_F1A.
2. P4A_F1A: F1's two-source name corrections (c7/f1_proof_r11.tsv: A 9, B+check 63); these move agree_unverified names to PDB spellings: count them
   as name corrections in the README even where the tracker status does not change.
3. Held from B (do not start until B's round-7 strongdef result arrives in $S/p4b/for_A.tsv): the three NODUPLICATES home ctors 0x00413200
   (CGame), 0x009F49B0 (CInkeyBuffer), 0x009F4A00 (CScratchBuffer) as Option S thin rows (vtgate2 BAD -> OK; about 5 moves with the pairs).
4. Since this round began: R6b (ad6372ff3e), C5-R1 (STL self rows onto the unmodified stlport header), EP8 landed c4f356919d, DN1 fix 41897b5eba.
