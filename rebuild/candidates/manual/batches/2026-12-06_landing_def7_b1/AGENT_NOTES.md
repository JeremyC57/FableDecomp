# Agent DEF7 (2026-12-06): the def lane after DEF6 (worktree $S/w23/wt_DEF7, HEAD 64f2559611)

## Status (kept current)
| folder | rows | state |
|---|---|---|
| runs/cuiicons | 0x00431C20 GetSizeofClass, 0x00431DD0 ??_G CUIIconsDef, 0x00456948 ??_G CHeroPostcardGeneratorDef | READY: new strict MATCH / RM / RM PASS; vtgate 0 unbound; vtcheck 0 mismatch; pk 0 NEQ; relsym 0; land_check pre PASS |
| runs/actz | 0x00842460 ??0CCreatureAction_ActivateZTarget (reference form) | READY: strict RM PASS (HEAD strict HEADER_POLICY); add-only opt-in FABLE_RETAIL_CCREATUREACTION_ACTIVATEZTARGET_CTOR (hdrcheck2 all =same); vtgate 0; vtcheck 0 mismatch; pk 0 NEQ; land_check pre PASS |
| batches/b1 | 0x00432E00 NUISystem::CUIIconsDef::Alloc (DEF6 source) | READY BEST AFTER runs/cuiicons: RM PASS strict; vtgate 0; vtcheck 0 mismatch; pk 0 NEQ |
| batches/b2 | 0x0062AE50 CWorld::EAControlledCreatureZTarget | HELD: DIFFER after 2 attempts (436 / 442 v 431, register allocation) |

Not reached (context): 0x0062E9B0 (ruling), 0x0069FFD0, 0x0085C190, 0x005CC091, 0x006290E0, 0x013B8B04, the other CWorld rows, scope items 2-5
(0x0062CBB0, 0x00404C70 + the ImeUi callees, 0x0062A180, 0x0062AA70 / 0x0062AB00, 0x013B8A98 / 0x013B8AAC, R1 follow-up). HELD.tsv lists each.

## Findings
- 0x00431BE0 ??0CUIIconsDef@NUISystem@@QAE@XZ is landed (out-of-line ctor) with a local data-only base model: its ??_G would inline the base dtors, so
  it cannot host the ??_G thin row; 0x00431DD0 carries DEF6's class model + an anonymous-namespace emitter (gdtor precedent).
- 0x0062E9B0: retail exe RTTI carries `.?AVCCreatureAction_HeroRangedWeaponUseDummy@?A0x13af75c9@@` (the PDBs' hash is ?A0xe59e1aad); GOTCHAS 501:
  table / Names lines use the exe's hash. The queue line's spelling uses the PDB hash.
- 0x005CC091 / 0x006290E0 / ActivateZTarget dtors: Ego_r + FableWin type records mark ~CCreatureAction_UnsheatheItemFromInventory and
  ~CCreatureAction_UseObject `public virtual compiler-generated` (R1: implicit). Retail 0x005CC091 stores no vptr (implicit-dtor COMDAT, GOTCHAS 73).
- 0x013B8B04 (best evidence, not proof: a CYesNo* also converts to CComponent*; no descriptive_names.tsv line exists for this name no PDB carries): CYesNo*: UndoBuyAbility 0x00576C4F / UndoBuyStat 0x00576ED1 assign it from CTCInventoryExperience::pYesNo, which
  Ego_r.pdb types `CYesNo *` (+0x1C4), beside g_pUndoMousePointer from PMousePointer (`CComponent *`); CancelUndo* call CYesNo::SetNoCallBack on it.
  CComponent-spelling emitters: 0x00570009, 0x005701DA (local models, no CYesNo header), 0x00576C4F, 0x00576ED1 (include NUISystem_CYesNo.h).

## Recipes / tools
- gen/ = DEF6's set retargeted (grade.sh tag DEF7_; vtgate_names.pkl rebuilt at wt_DEF7) + gen/sbs.py (capstone unified diff retail v ours, reuses
  bytecmp.py's COFF reader; objdump/cmpfn desync on these objects). vland sweeps pragma variants on a DIFFER and leaves the LAST variant
  (`#pragma optimize("",off)`) in its work dir: diff a cl1.sh base-flag compile, not the vland object.
- land_check pre: `cd /home/user/FableDecomp; S=... python3 .../coordinator/land_check.py pre <run> --claim DEF --work $A/lc/<run>` (it runs git
  internally; I ran none). The grade must be a Bash run_in_background job (a `&` child dies with the call).
- ??_G respell without a ctor row: anonymous-namespace `delete new X;` emitter (gdtor precedent) when the class's landed ctor row has a data-only
  base model; a thin `#include` row when a landed row stores the vptr with the right model (0x00456948 <- 0x0045D613).
- 0x0062AE50 notes for the next try: retail keeps player in ebp / hero edi / target esi / bool bl, recomputes hero+0x44 for the TCI_TARGETING
  (const LowerBound 0x004365B0, PeekTC) and TCI_HERO_RANGED_ATTACKS lookups; CTCTargetingBase::GetPTargetedThing is vftable +0x84;
  TCI_TARGETING 8 / TCI_TARGETED 9 bits are CThing +0x20 bits 8 / 9, TCI 129 = +0x30 bit 1. (post.sh's NEQ copies on b2 came from vland's last sweep variant, optimize off: not a finding.)
  IS_THING_ALIVE<CThing*> / <CThingPlayerCreature*>, both LowerBounds, bitset::test and HasTC (DEF6's recipe rows had none): check which added
  header (CTCTargeted.h / CGamePlayerInterface.h / CTCTargetingBase.h) un-forceinlines them.
No git run by me.
