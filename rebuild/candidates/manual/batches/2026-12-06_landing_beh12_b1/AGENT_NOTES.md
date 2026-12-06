# Agent BEH12 (2026-12-06): behaviour lane after BEH11 (worktree wt_BEH12 = HEAD c566cd6a43)
Tools: BEH11's tools/ copied (paths -> agentBEH12 / wt_BEH12, oracle tag BEH12_). env.sh waits on $S/LANDING_IN_PROGRESS; envr.sh = reads only.

## Item 1: the Allocs the new headers unblock (first drafts, cmp.sh + vtgate2)
| row | leaf | vtgate2 | state |
|---|---|---|---|
| 0x00902E99 EatAtHome | EQ 36 | OK (EatAtHome + EatAtTable vftables: first pass of the EatAtTable / EatAtHome virtual models) | b1 |
| 0x00902D71 MinionSitOnSeat | EQ 36 | OK | b1 |
| 0x00902532 LightWorkCandle | EQ 36 | OK with rsA's self (VTG_EXTRA); at HEAD BAD only slot 15 (0x00946630 stand-in) | b2, BEST AFTER rsA |
| 0x009025C7 GameMaster | EQ 39 | BAD slot 3 only: 0x0094C850 landed QAE_NXZ, T3 nf423 (col 2) / nf305 (text); 15 other slots OK | HELD (T3) |
| 0x00902D95 MinionSitOutside | EQ 36 | BAD slot 5 only: 0x00939060 landed UAEEXZ, T3 access4 + nf317 (col 2), large local model | HELD (T3) |
Clean family: Clean's default ctor is user-declared public in Ego_r + FableWin (ctorq) -> Clean.h needs a _CTOR declaration opt-in;
CleanHouse / CleanWork ctors compiler-generated. CleanHouse slot 13 = 0x00917AF0 (landed with the wrong signature).

## Run rsG (6, graded): ??_G thin rows (PRIORITY beh10 / beh11) + the CrowdBase implicit dtor
008FEB97 GoToBed (TU 0x00901F0D), 008FF271 SitOnSeatBase (TU 0x0090215C), 008FF36F SitAtHome (TU 0x009021F9), 00900A51 CrowdBase / 00902885 Podium
(TU 0x00902E3B): vtgate2 on each host TU: slot-0 ??_G bytes EQ. The CrowdBase / Podium ??_G call ??1CAIStateGroup_MinionBehaviourCrowdBase@@UAE@XZ
(FableWin, one PDB set): 0x00900A2E was landed as the generated ??1CAggregate_00900a2e@@QAE@XZ, so it joins the run as a thin row on the same TU
(COMDAT bytes = retail). TABLE: 2 deletes (the stand-in Destruct lines, witnesses 0x00900A51 / 0x00902885). relabel.tsv: catalog labels.
vland --recheck-landed strict: 6 RELOCATION_MATCH PASS; WARN only STANDIN_LEAF / RELOC_NAME (catalog labels -> relabel.tsv).
0x00917050 / 0x009170B0 were already respelled to the PDB names at HEAD c566cd6a43 (T3 nf303 port lines remain: full local model, not done).
## Run rsA (4: + binder 0x00917B50; 0x004C9030 split off to rsC): 0x00917AF0 (rename + port onto CleanHouse.h _VIRTUAL_MODEL; leaf sha identical to HEAD 9f1ed56d0d4c, EQ 89), 0x00946630 (rename +
port onto LightWorkCandle.h _VIRTUAL_MODEL via PeekWorld / PeekGameTimeManager; EQ 19; callee GetS_946630 -> PeekWorld, TABLE delete), 0x00917A10 (rename:
access only in the row-local model). trk/rec.json = naming_status --dump-rec of wt_BEH12 unchanged (64,281 records).

## Batches (new Allocs; strict headers + strict leaf, all RELOCATION_MATCH + test PASS, 0 WARN)
| batch | rows | notes |
|---|---|---|
| b1 | 0x00902E99 EatAtHome, 0x00902D71 MinionSitOnSeat, 0x008FFF34 CleanWork | independent of the runs. vtgate2 OK (first pass of the EatAtTable / EatAtHome virtual models and of CleanWork on Clean.h) |
| b2 | 0x00902532 LightWorkCandle, 0x008FFEF4 CleanHouse | BEST AFTER rsA (slots 15 / 13): vtgate2 OK with VTG_EXTRA=rsA/SELF_SYMBOLS.tsv; BAD at HEAD only on that slot |
Each: QCHK (EQ, Alloc relocations = ??2 / ??0<base> / ??_7<C>), PPCHECK ctor_decls=0 (R1: row classes compiler-generated), pk 0 NEQ with the base ctor
COMDATs EQ at 0x009019AA / 0x008FF247 / 0x00900008 (CleanWork / CleanHouse call the declared Clean ctor). Header opt-ins (add-only, overlay $A/HEADERS):
- CAIStateGroup_EatAtHome.h `_EATATHOME_ALLOC_DECLS` (in _VIRTUAL_MODEL; its sizeof assert pinned AT(23))
- CAIStateGroup_LightHomeCandle.h `_LIGHTHOMECANDLE_REAL_PCANDLE` (CIntelligentPointer.h include + class CThing; the real member wraps the pad line)
- CAIStateGroup_Clean.h `_CLEAN_CTOR` (public ctor, user-declared in both type records; spelling in one PDB name set, FableWin); assert pinned AT(31)
- CAIStateGroup_CleanHouse.h `_CLEANHOUSE_ALLOC_DECLS`; assert pinned AT(28)
hdrcheck2 (hdrcheck_latest.txt): 4 CHANGED, default=same, every pre-existing macro =same; only _CLEAN_CTOR DIFF (new). ppsub over the 15 landed
includers of Clean / CleanHouse / EatAtHome / LightHomeCandle / LightWorkCandle.h: differ=0.

## Held (batches/held/src keeps the sources)
- 0x009025C7 GameMaster Alloc: slot 3 0x0094C850 T3 nf423 / nf305 (RULINGS 2). Source is final otherwise (GoToPub ctor declared by the landed
  header, ??0CAIStateGroup_GoToPub@@QAE@XZ = landed 0x00900173; GoToPub's ctor is compiler-generated in both PDBs, so an R1 follow-up may wrap that
  declaration as _R1_IMPLICIT_CTOR, then check pk for the gained ??0CAIStateGroup_GoToPub COMDAT at 0x00900173 and vtgate2 on ??_7CAIStateGroup_GoToPub).
- 0x00902D95 MinionSitOutside Alloc: slot 5 0x00939060 T3 access4 / nf317 (RULINGS 3).
- rsC 0x004C9030: RULINGS 1.
## Not reached
- CThing unit (item 3): not attempted (context). One measured fact for the in-class attempt: the only code-pointer reference to 0x004CD4D0 in
  Fable.exe is InitThingTypes 0x00522A20 (reloc_bindings witness), while retail inlines operator new 0x004C7380 into it; the attempt (CThing.h
  opt-in wrapping the existing `static CClass* __fastcall Alloc();` line, tools/inclass.py style) must show the owner TU emitting it.
- 0x00917050 / 0x009170B0: their selves are the PDB names at HEAD (rec.json self_leaf), status split_fixable: binder 0x00917130 (Update) still binds
  the made-up ?GetPLogPile / ?GetPBonfire@...@QAEPAVCThing@@XZ. Its respell changes the return type (CThing* -> CThingObject*, private const ABE) of
  its row-local model: a port onto CAIStateGroup_ThrowLogsOnFire.h _VIRTUAL_MODEL (R522-7), not done. Their nf303 port lines remain.
- Item 4 (0x00970610 / 0x0095B280 ports, Cover / HoverHornetQueen Allocs, 0x00934920, PRIORITY beh8 rest, CThingMarker, JackOfBladesStage3).
- Follow-ups: NAME_FIXES.tsv (CleanWork / CleanHouse ??_G thin rows once b1 / b2 land; the QAE binders of 0x004C9030).

## Landing order
1. rsG: relabel.tsv -> run (TABLE_CHANGES 2 deletes). Independent.
2. rsA: run (TABLE_CHANGES 1 delete + 1 replace, RENAME_MAP binder 0x00917B50). Independent of rsG.
3. b1: headers EatAtHome.h + Clean.h (batches/b1/HEADERS) -> 3 rows. Independent of the runs.
4. b2 (after rsA, and after b1's Clean.h): headers CleanHouse.h + LightHomeCandle.h -> 2 rows.
5. rsC: only on a ruling (RULINGS 1).

## Caveats
- CleanWork's Ego_r layout: struct_layouts_egor.tsv `@STRUCT CAIStateGroup_CleanWork 40 0` (sizeof 0x28, no own members), as the row says.
- b1's VTGATE.txt was written with VTG_EXTRA=rsA; the three b1 rows also read GATE2 OK without it (cmp.sh objects, measured before rsA existed).
- The `??_G?$CIntelligentPointer@VCThing@@` copy (table address 0x004A9710) gained by EatAtHome / SitOnSeat / LightWorkCandle reads NOADDR in pk_all
  at this HEAD (vtgate2 NOTE: bytes NEQ, template helper); the NF532-4 identity check against the landed 0x00901F0D copy was not run.
- rsA strict-headers grade (final four rows): 0x00917AF0 / 0x00946630 RELOCATION_MATCH PASS, 0x00917A10 / 0x00917B50 HEADER_POLICY (unchanged row-local models).
