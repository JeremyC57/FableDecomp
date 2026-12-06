# Agent BEH, round one (2026-12-06): CAIStateGroup `tailjmp` Alloc factories

## Result
50 rows graded, 50 RELOCATION_MATCH + test PASS under `LANDVERIFY_STRICT_HEADERS=1 LANDVERIFY_STRICT_LEAF=1`
(`FABLE_HDR_OVERLAY=$A/HEADERS`, `FABLE_ROOT=$W`), no WARN lines, no RELOC_IDENTITY, 0 held.

| batch | rows | matched | held | folder |
|---|---:|---:|---:|---|
| b1 (pilot) | 10 | 10 | 0 | `$A/batches/b1` |
| b2 | 20 | 20 | 0 | `$A/batches/b2` |
| b3 | 20 | 20 | 0 | `$A/batches/b3` |

All 50 rows are the 22-byte (25 for 0x00901139, `push imm32`) `/Os` shape `push size; call operator new 0x00BFEA1A; test; pop;
je; mov ecx,eax; jmp <ctor>; xor eax,eax; ret`. Each row is `return new <Class>;` under `#pragma optimize("s",on)`, through the
class's shared header (polymorphic retail branch), with a self-contained behaviour test in the pilot's form.

## Recipe (what worked)
1. **Polymorphic branch, not the flat struct.** The flat generated struct has no base, so `CAIStateGroup_X*` would not convert to
   `CAIStateGroupBase*` without a cast. Every row uses the header's retail branch (`*_VIRTUAL_MODEL`, `FABLE_RETAIL_CAISTATEGROUP_<X>`,
   or the unconditional class) with `FABLE_RETAIL_CAISTATEGROUPBASE` + `_MEMBERS` (+ `FABLE_RETAIL_CINTELLIGENTPOINTER`).
2. **Defines:** the minimal set (base, members, intelligent pointer, branch macro, plus the header's own "Needs" list) compiled for
   45 of 50; the rest took one or two named extras (0x00901603 `_RECOVERSTEALABLEITEM_UPDATE`; 0x009024AE `_FILTER`, `_AIACTIONS`,
   `_MOVEGOODSBASE`; 0x00901F6B the existing `FABLE_RETAIL_MINION_CRIMINAL_NATIVE_CTOR_PASS31` / `_UPDATE_PASS24` + `_AIACTIONS`;
   0x008FDC07 `_GAZE` + `_GAZE_UPDATE`; 0x00902424 `_AIACTIONS`).
3. **Opt-in** `FABLE_RETAIL_<CLASS>_ALLOC_DECLS` (44 headers; list in `OPTIN_MACROS.txt`): declarations only, inserted at the END of
   the polymorphic class body after an explicit `public:` (nothing follows, so no access label to restore). It declares what the
   branch lacks: the out-of-line ctor `??0<C>@@QAE@XZ`, `static CAIStateGroupBase* FABLE_FASTCALL Alloc()` when only the flat branch
   had it, and `virtual void Update()` (PDB access: U = public, M = protected) where the class was otherwise abstract
   (OpinionReactionRoot, StealStealableItem, MinionFaceHero, MinionPutOutFires, BanditSitRoundCampfire). Every spelling checked in
   `egor_pdb_names.tsv` + `fablewin_pdb_names.tsv` (all 50 ctors and Allocs are in both PDBs). Existing opt-ins reused where they
   declare the same thing (GETNAME_ALLOC for Alloc in the VM headers; MinionReactToCriminal's ctor / Update).
   Zero-edit rows (header already complete): 0x00902556, 0x0090259B, 0x00902A5E, 0x009023B6, 0x009023CC, 0x0090240E.
4. `pin_asserts.py` after every header edit (moved `FABLE_STATIC_ASSERT` lines pinned to their old names); `hdrcheck2.py`:
   `default=same` and every pre-existing macro `=same` on all 44 headers (`hdrcheck_latest.txt`; notes in b3/HEADERS_TOUCHED.txt).

## Checks added beyond vland (recommend them for round two / DEF)
- **RELOCATION_MATCH does not check the relocation symbol names.** The first LightHomeCandle draft graded RELOCATION_MATCH with the
  ctor bound as `??0CAIStateGroup_LightHomeCandle@@AAE@XZ` (private): the header's GetName/Alloc line ends in `private:`, and the
  opt-in inherited it. These ctor addresses have no entry in `rebuild/oracles/reloc_bindings.tsv` (no landed caller), so nothing else
  in the lane catches a wrong access / spelling on them. All 44 opt-ins were then regenerated in the end-of-class form and every batch
  regraded. `tools/grade.sh` now checks every object's relocations equal exactly {`??2@YAPAXI@Z`, `??0<C>@@QAE@XZ`} and that
  it has no section beyond .drectve/.debug$S/.text/.debug$F (no COMDAT copies, so no pick-any exposure). All 50 pass.
- **Placement check** (`tools/ppcheck.sh`): the preprocessed row declares the ctor exactly once. clang passing does not prove the
  opt-in sits in the branch the row compiles (an opt-in in the wrong branch leaves an implicit inline ctor: different bytes).
- Negative control on the first row: without `#pragma optimize("s",on)` the row DIFFERs and vland's sweep finds `["s"]`.
- cl hang guard: `tools/grade.sh` watches cl.exe processes of its own grade dir (150 s); never fired. Every source clang-prechecked.

## Header debt seen (not fixed, rows work around it)
- CAIStateGroup_BriarRose.h, _GoToBed.h, _KidReactToBlockage.h name `CThingCreatureBase` / `CThing` without declaring them: the opt-in
  adds the forward declaration before the class head under the same macro (RULINGS_NEEDED.tsv).
- CAIStateGroup_VillageTaskTorch.h, _Patrol.h, _Horn.h, _SecuritySweep.h use `CIntelligentPointer` without including it: rows include
  `engine/CIntelligentPointer.h` first, with a comment.
- BriarRose / VillageTaskTorch / VillageTaskPatrol headers declare `virtual ~X()` although the PDBs flag the destructor
  compiler-generated (WanderAroundShops header note); irrelevant to Alloc bytes.
- CAIStateGroup_MinionFaceHero.h: `_INITIALISE` alone hits the header's own `#error` (pre-existing).

## Names
No wrong landed spelling found: every landed ctor row's leaf is `??0<C>@@QAE@XZ` (struct-keyed local models, public); `NAME_FIXES.tsv`
is empty. No descriptive names used. No "one PDB" names: every Alloc, ctor and added Update is in Ego_r.pdb + FableWin.pdb.
Sizes: the `push` size equals the Ego_r.pdb sizeof and the header's assert for every row, including the five whose pool `size_check` was
blank (GoToBed 0x60, BanditSitRoundCampfire 0x30, VillageTaskTorch / Patrol / Horn 0x20: `struct_layouts_egor.tsv` 96 / 48 / 32).

## Left for round two (BEH pool)
- ~30 remaining `tailjmp` CAIStateGroup rows with a header (SitForMeal, PrepareMeal, GoToPub, SellToBuyer, FollowPlayer, Balverine*,
  JackDragon, BriarRoseWillUse, MinionReactToTrespassing/Crime, CreatureRangedCombat2, CreatureSeekEnemyUnderground, DeedReactionRoot,
  BanditKingLunge/ThrowWeapons, VersusScorpionKing, MinionFollowThing, CarryCrateAndFollow, TavernServer, ScreamerPursueTarget,
  HoverWanderAroundThing, JackOfBladesStage1/2, HoverHornetQueen, ScorpionKing, WorkSawingWood, WorkHammerAnvil): same tools
  (`tools/autoret.py` + `autoret2.py`), expected to go the same way.
- 72 `inline` CAIStateGroup rows with a header, then the 52 no-header ones, modes, scripts (AUTH30 R2 nf88 form), CThing* last.
  `inline` rows emit the class vftable as a COMDAT, so the RELOCSYM/section check will flag them: the vftable slot spellings then
  matter (pick-any).

## Tools (`$A/tools/`)
`env.sh` (environment), `pdb.py` (a class's names in the three PDB sets), `rowinfo.py` (retail shape + landed callee leaves),
`optin.py` (add the opt-in; `BRANCH`, `NOCTOR`, `VIA_GETNAME`, `FWD`, `ALLOCSRC` env), `mkrow.py` (row + test + spec line; `EXTRA_INC`),
`autovm.py` (VM-header rows), `autoret.py` / `autoret2.py` (retail-branch rows; `ADD_UPDATE`, `EXTRA_DEFS`), `precheck.sh`, `ppcheck.sh`,
`grade.sh` (precheck, payload, oracle, strict vland with watchdog, RELOCSYM check), `build_batch.py`, `handback.py`.
