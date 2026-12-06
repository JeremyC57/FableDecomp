# Agent BEH8 (2026-12-06): the behaviour lane after BEH7 (worktree wt_BEH8, HEAD fa5a56ef30)

Tools: BEH7's `tools/` copied (paths -> agentBEH8 / wt_BEH8, oracle tag BEH8_). New:
- `triage.py` (-> `triage.tsv`): BEH7's 57 held / not-attempted inline rows, full retail vftable (every slot, inherited ones too) classified by the
  spelling bound at each slot: OK (a U/M/E virtual of a class in the RTTI chain, `ghidra_out/rtti_bases.tsv`), STANDIN (QAE / _Methods / YI /
  other class), NOBIND (unlanded). 34 STANDIN, 22 CLEAN, 1 NOBIND.
- `basevt.py`: per intermediate base, its own vftable (first `mov [esi],imm` of its ctor) vs CAIStateGroupBase, and each derived row vs the base.
- `ctorq.py <Class>...` (METH=~X for a dtor): ctor/dtor attrs in Ego_r / FableWin type records (r1flags.py's parser).
- `vopt.py <addr> <Class> <vft> <macros|includes|fwd:X> <header> [alloc]`: add-only `FABLE_RETAIL_<CLASS>_R1_DECLS` opt-in after the class head of
  the branch active under the given macros (located with clang -E line markers): one declaration per retail vftable slot bound to a <Class>
  spelling the branch lacks (llvm-undname of the bound spelling: access, const, types), in slot order, plus Alloc. Pins later static asserts.
- `hopt.py <Class> <SUFFIX> <decl> <comment>`: a hand-written add-only opt-in after the class head. `realmem.py`: wrap an opaque
  `unsigned char M[N]` line in `#ifdef _REAL_<M>` / real member / `#else` / line / `#endif`. `ovl.py`: no-header override declarations from the slots.
- `mkib.py <batch> <addr> <macros> <basehdr|-> <notes> [acc|decl|cmt ...]`: the R1 inline row (header form, or no-header class on the base header).
- handback.py: picks up every `// agent BEH8` opt-in macro a row defines; a `HELD:` reason forces HELD.

## Item 1: BEH7's 40 NOT_ATTEMPTED + 4 NOT_DONE inline rows (R1 implicit-ctor form)
**Recipe for an intermediate base** (what BEH7's TrollBase / MazeBase rows did, generalised):
1. Take the chain from rtti_bases.tsv (the call target names only the nearest out-of-line ctor; HoverMovementBase / HoverAttack are inlined).
2. Base ctor user-declared in both PDBs (FlyingThingBase, public): declare it (`_CTOR` opt-in); the row emits no base ctor COMDAT.
   Base ctor compiler-generated (all others): use the base's real-member branch (a real CIntelligentPointer member), no ctor declared; the gained
   `??0<Base>` COMDAT reads pk EQ at the retail address. Where the branch declares the CG ctor (MinionReactToCrime), wrap it (`_R1_IMPLICIT_CTOR`).
   Where only an opaque branch has the retail slot order (MinionSitOnSeatBase VIRTUAL_MODEL), `realmem.py` gives it the real member.
3. Every slot of the emitted vftable must be the bound spelling: `vopt.py` on each class of the chain that lacks overrides (base first).
4. Slot 0: retail ??_G of the Hover rows stores HoverMovementBase's vftable before calling ~EnemyCreatureBase: ~HoverMovementBase is
   user-declared (protected virtual, both PDBs) and inline. `_INLINE_DTOR` opt-in: `protected: virtual ~CAIStateGroup_HoverMovementBase() { }`
   (an empty inline body, the only definition BEH8 added to a header; RULINGS_NEEDED #1).
5. `qchk.sh` (EQ + vtgate + Alloc relocations = ??2 / ??0<nearest out-of-line base> / ??_7<C>) before every grade; it caught nothing wrong after
   the first Hover attempt (slot-0 ??_G NEQ -> step 4).

| batch | rows | matched | held | notes |
|---|---:|---:|---:|---|
| b1 | 3 | 3 | 0 | pilot: BirdStartled (hdr, user-declared base ctor), SmallBirdWander (nohdr), DeedReactionRootFromSleep (CG base, real IP) |
| b2 | 3 | 3 | 0 | MeleeCombatNearbyAttackWhenVeryClose, MeleeCombatNearby (base + class _R1_DECLS), MinionSleep (GoToBed real branch, no _ALLOC_DECLS) |
| b3 | 4 | 4 | 0 | HoverWander, HoverKeepInArea, HoverAttack, HoverAttackArea (_INLINE_DTOR); graded with 0x009028E3 too, which moved to b6 |
| b6 | 1 | 1 | 0 | MinionReactToCrimeFromSleep (base ctor + dtor R1-wrapped; graded in b2, then b3, final form here) |
| b4 | 8 | 7 | 1 | SitAtWork, SitAtSchool (nohdr, base VIRTUAL_MODEL + _REAL_POWNER), MinionGuardFollowPlayer (nohdr, new slot 14, 2 members), MinionGuardHeardYellForHelp (ctor + copy ctor + dtor R1-wrapped), Drunk, WifeGiveYouGift (_CTOR block, its ctor R1-wrapped), OpenAndCloseShop; HELD JackOfBladesStage3 (NF532-4 ~vector NEQ) |

All matched rows: RELOCATION_MATCH strict headers + strict leaf, test PASS, no WARN / RELOC_CONFLICT / RELOC_IDENTITY, RELOCSYM OK, PK 0 NEQ,
VTGATE OK (slot 0 ??_G bytes EQ), PPCHECK 0 ctor declarations for the row class. b2's 0x009028E3 was graded there with the base ctor declared,
then re-done in b3 (b2/vland.log still lists it; b2/spec.tsv does not).
HELD.tsv (item 1): 36 HELD (13 carried from BEH7, 23 by full-vftable triage: a slot bound to a landed stand-in; their respells are the
NAME_FIXES.tsv candidates), 2 NOT_DONE (MinionSitAtInn: its header forces the base branch with the wrong new-virtual order; PerformAction: template
base, RULINGS #3), 1 b4 hold (JackOfBladesStage3, NF532-4). Item 1 total: 19 rows graded (b1-b4, b6), 18 matched, 1 held; 38 not graded (held / not done).

## Item 3: the CThing-family Allocs (b5) -- user-declared ctors in both PDBs (R1_CTOR_FLAGS.tsv), so declared with the PDB access (public)
Form: the landed CThingObject::Alloc 0x00527320 (`new (false) C` through FABLE_RETAIL_CTHING_OPERATORNEW's CThing::operator new(size_t, bool)
0x004C7380, the ctor a sibling tail jump; /O2, no pragma), but on each class's shared header (no local class). `tools/mkthing.py`.
- CThingTrackNode 0x00527360: existing `_CTOR` declaration (preamble of the landed FlipTrackDirection 0x00836DE0).
- CThingNoise 0x00527380, CThingVillage 0x0052AC70, CThingSoundEmitter 0x00527340, CThingAICreature 0x005272E0: new add-only `FABLE_RETAIL_<CLASS>_CTOR`
  (public default ctor; CThingNoise's only in the non-HEARING branch, whose HEARING twin already declares it). Village's ??0 spelling is in one PDB
  name set (FableWin), used as proven (owner 2026-11-30); both type records mark it user-declared.
- CThingPlayerCreature 0x0052B880: the retail branch already declares the ctor.
6/6 RELOCATION_MATCH strict + PASS, RELOCSYM = {??2CThing@@KIPAXI_N@Z, ??0<C>@@QAE@XZ}, pk 0 copies (no COMDATs gained), no vftable emitted
(PPCHECK's R1 count reads 0 by design: these ctors are declared). Held: CThing::Alloc 0x004CD4D0 (RULINGS #6), CThingMarker::Alloc 0x0052AD00
(bytes EQ, vftable gate BAD, RULINGS #5; source kept in held_src/).

## Headers (overlay $A/HEADERS, 21 headers; hdrcheck2 on the whole overlay in hdrcheck_latest.txt: default=same for all 21, every pre-existing
macro =same; DIFF only for the BEH8 macros). Macros added (all add-only):
- `_R1_DECLS` (vopt.py): MeleeCombatNearbyBase, MeleeCombatNearbyAttackWhenVeryClose, MeleeCombatNearby, MinionSleep, HoverWander, HoverKeepInArea,
  JackOfBladesBase, JackOfBladesStage3, Drunk, WifeGiveYouGift, OpenAndCloseShop.
- `_R1_IMPLICIT_CTOR` (r1wrap.py): MinionReactToCrime, Drunk, WifeGiveYouGift, MinionGuardHeardYellForHelp (+ its copy ctor line);
  `_R1_IMPLICIT_DTOR`: MinionGuardHeardYellForHelp (RULINGS #2).
- `CAISTATEGROUP_FLYINGTHINGBASE_CTOR`, `CAISTATEGROUP_BIRDSTARTLED_ALLOC_DECLS`, `CAISTATEGROUP_HOVERMOVEMENTBASE_INLINE_DTOR` (RULINGS #1),
  `CAISTATEGROUP_MINIONSITONSEATBASE_REAL_POWNER` (realmem.py), `CTHINGNOISE_CTOR`, `CTHINGVILLAGE_CTOR`, `CTHINGSOUNDEMITTER_CTOR`,
  `CTHINGAICREATURE_CTOR` (engine/CThing*.h: list for the large includer sets; CThing.h itself unchanged).
- hdrcheck2's probe can miss a macro whose branch needs others (e.g. CTHINGAICREATURE_CTOR reads same[145]); the graded rows exercise each.

## Extra checks after the advisor review
- `tools/gcheck.py`: our slot-0 ??_G call targets vs the spellings bound at retail's ??_G call targets (vtgate compares slot 0 by bytes only).
  All 19 inline rows call the same functions; 4 differ only in spelling: retail's base dtors 0x008FE394 / 0x008FD8D7 / 0x008FE094 are landed as
  `@FableDestVal_<addr>@4` stand-ins, while our rows emit the implicit base dtor COMDAT under the PDB spelling (same instruction shape as retail;
  pk NOADDR). 0x009028E3 had referenced ~MinionReactToCrime as an external (the header declared it): its dtor line is now R1-wrapped too
  (`_R1_IMPLICIT_DTOR`) and the row was regraded alone as b6. NAME_FIXES.tsv carries the 3 dtor respells; RULINGS #7.
- hdrcheck2 probes that read `(cpp-err)` (DRUNK_CTOR, WIFEGIVEYOUGIFT_CTOR, CTHINGVILLAGE_DEFINITION): their landed includers (2 + 2 + 2,
  incl. the ctor rows 0x008FE5B8 / 0x008FE72B) preprocess identically with and without the overlay. `tools/ppall.sh` did that for every landed
  source that includes an overlay header (or CAIStateGroupBase.h / CThing.h / CThingGameObject.h / CThingCreatureBase.h): 4,850 files, 0 differ,
  0 preprocessing errors (ppall.txt). This stands in for an includer regrade.
- All 19 inline rows: R1_CTOR_FLAGS.tsv column 7 = `compiler-generated (both)`; the inlined middle bases HoverMovementBase / HoverAttack are
  compiler-generated in both PDBs too (ctorq.py); no source says `NOT IN PDB SETS`.
- The JackOfBladesBase.h / JackOfBladesStage3.h overlays serve only the held row 0x009032BC (drop them if it stays held).
- gname.py on the matched rows: 16 slot-0 ??_G stand-in respells appended to NAME_FIXES.tsv (as BEH7 did).

## land_check pre / pk_all vs HEAD
land_check.py `pre` takes a land_scripted run dir (none this round: no respell run). Its screen and holds stages done by hand for the 25 graded
addresses: no T3_PORT_QUEUE / COORDINATION_CLAIMS line names any, no .obj / .exe / >400 KB / hex dumps under batches/. pk_all per row object
(PK.tsv per batch): 0 NEQ except b4 0x009032BC (held). Gained COMDATs: ??0<Base> (EQ at the retail ctor address), ??_G<C> (NOADDR / EQ),
CIntelligentPointer copies (EQ / EQ_AMBIG).

## Not reached (context)
Item 2 (respell runs for the 13 BEH7 stand-in holds + the 23 new ones in NAME_FIXES.tsv; the 20 slot-0 ??_G respells), item 4 (BackAwayUpdate
0x00986830 733 bytes, HeroTitleAtHero / ToSelf IsRunnable 262 bytes, MarriageCommentUpdate, 0x008BB6F0's self), item 5 (nested entity-script
Allocs, level-script members). All lvw_* grade dirs deleted.
