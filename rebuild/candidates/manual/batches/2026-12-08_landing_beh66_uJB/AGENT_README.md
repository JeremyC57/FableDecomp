# BEH66 run uJB (land_scripted, PRIORITY beh66): the JackOfBladesFlash ??_G / ??1 as thin ctor-owned rows (after uJF, landed)
| row | old self | new self | sets |
|---|---|---|---|
| 0x008E3700 | ?CModeJackOfBladesFlash_scalar_deleting_destructor@@YIPAXPAUCModeJackOfBladesFlash@@HI@Z (made-up free __fastcall stand-in, slot 0 of 0x012857A8) | ??_GCModeJackOfBladesFlash@NCreatureMode@@UAEPAXI@Z | Ego_d (one PDB; Ego_r / FableWin carry the debug ??_E) |
| 0x008E3720 | ??1CModeJackOfBladesFlash@NCreatureMode@@UAE@XZ (unchanged) | same | FableWin 0x028496A0 (one PDB) |
- Both rows become `#include` of the landed ctor row 0x008D7E60 (uJF), with no code of their own: the NF467 / nf424 ctor-owned unit form, as uCG's 0x0073FD80. The ctor object
  emits the vtable, ??_G and the implicit ??1 as pick-any COMDATs, each EQ at its retail address.
- 0x008E3720 at HEAD was NOT row-less (BEH65's NAME_FIXES line said so): it was landed on a row-local model (local CAnimFilterBase / CAnimFilterOfGroup / CTCCreatureModeManager /
  CModeJackOfBladesFlash) and defined the ctor ??0CModeJackOfBladesFlash@NCreatureMode@@QAE@AAVCThing@@@Z STRONGLY with a made-up body ("emission only"; Filter(CCharString())).
  That strong non-retail ctor clashed with 0x008D7E60 (LNK2005 at HEAD) and HEAD's object had 2 NEQ copies; both are gone.
- Option S: FableWin creature_modes.obj holds the ctor (140), ??_E (143) and ??1 (144): one retail compiland.
## Gates
- vland --recheck-landed strict headers + strict leaf (logs/vland_s1.log; HEADERS: none, the landed headers only): 2 / 2 RELOCATION_MATCH + PASS, no WARN once the catalog relabel
  (relabel.tsv: `scalar deleting destructor') is applied to the oracle name (before it: STANDIN_LEAF on 0x008E3700 only, the underscore label). HEAD: 0x008E3720 raised 3
  SHARED_HEADER_AVAILABLE WARNs (logs/head_grade.txt); none now.
- pk_all (main HEAD bindings / post tables): 0x008E3700 EQ 12 / NEQ 0; 0x008E3720 EQ 11 / NEQ 0 main, EQ 12 / NEQ 0 post (the ??1 binding). HEAD's 0x008E3720 object: NEQ 2
  (logs/pk_head_008e3720.tsv). Every pick-any copy is the ctor object's (the same TU text), so it is symeq-identical to landed 0x008D7E60's copies (uJF's NF532-4 waiver set).
- Link census (logs/LINK_census.txt: all 21 landed sources naming CModeJackOfBladesFlash): HEAD 3 LNK2005 (0x008E3720's fake ctor v 0x008D7E60, plus two unrelated pairs:
  GetSubDef<CSpecialEffectsDef> 0x008DEC80 / 0x008D7F10, ScorpionKingTailPlunge ctor 0x008E37C0 / 0x008D81F0); post 4: the same two unrelated pairs and the two thin rows' included
  ctor v 0x008D7E60 (Option S, the thin-row form, as 0x0073FD80 v 0x0073FCE0).
- Tracker (trksim2): exactly 1 move, 0x008E3700 agree_unverified -> agree_pdb. Witness: 2 / 2 RELOCATION_MATCH, 0 rows miss a pair (with TABLE_CHANGES); the one slot gap is the
  ??_E slot-0 derived line (not landed). One R499-2 other-spelling pair is HEAD's: ??1CModeStandBase@@UAE@XZ at 0x0073D860 (self QAE, split_fixable already).
- land_check pre (no-claim copy): PASS.
- vtgate2 (logs/vtgate2.txt): ??_7CModeJackOfBladesFlash@NCreatureMode@@6B@ all slots OK in both objects; the one BAD line is the shared-header ??_ECAnimFilterBase pick-any
  note (slot 2 of 0x0122FFCC), the copy uJF's NF532-4 waiver covers. pk column 2: ??_GCAnimFilterBase is EQ_AMBIG (EQ 0x00834CD0, NEQ 0x00429A45); symeq 2bac4ed7ec7e, the same
  as landed 0x008D7E60 / 0x0073FC10. Gained COMDATs v HEAD's objects (evidence/SYMEQ_pickany.txt): 20 / 8, every one symeq-identical to landed 0x008D7E60's object.
- s_unit_check (logs/s_unit_check.txt, on a shadow with the thin rows, --objdir): OK owner 008d7e60 members 008e3700 008e3720 (DEF ok); catalog failures 3 = HEAD's 3.
## Table lines
- TABLE_CHANGES 1 add: ??1CModeJackOfBladesFlash@NCreatureMode@@UAE@XZ -> 0x008E3720, witness 0x008E3700 (its ??_G calls it); the queue line's "no binding yet".
- relabel.tsv: 0x008E3700 name `scalar deleting destructor' (catalog / manifest had `scalar_deleting_destructor').
- No header, no descriptive line. Tests: HEAD's (behaviour copies, unchanged).
