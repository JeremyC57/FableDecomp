# Agent DEF5 (2026-12-06): the def lane after DEF4, R1 ruled (worktree $S/w23/wt_DEF5, HEAD 82b7bd14e9)

## Implicit-ctor (R1) form for `inline` def Allocs: probe x/bonus (CBonusItemDef 0x0044F9AF)
- Row = shared header with no ctor declared + `return new C;`, size pragma AFTER the includes. VC7.1 /Os inlines the implicit ctor
  (base ctor call 0x0044C0C0 + vtable store) exactly as retail (36 bytes) and also emits the implicit ctor COMDAT ??0C@@QAE@XZ (pk EQ at
  the retail out-of-line copy, e.g. 0x0044C37E) and the vftable ??_7C@@6B@ (+ ??_G / ??_E, ~CSubDefClassBase, ~CDefClassBase,
  ??_GCDefPointeeBase EQ 0x0042D9A0).
- New gates for this form (objcheck's "ctor declared once / 3 externals" no longer applies):
  1. ctor declared zero times in the preprocessed row;
  2. gen/vtcheck.py: the emitted ??_7 slots (relocation symbols) vs the retail vftable slots (names via reloc_bindings / labels_rtti_port);
  3. ??_G vs retail slot 0 bytes; 4. pk_all on the graded lvw object, NEQ -> comdathash vs a landed same-TU object.

## Batches (all strict headers + strict leaf, tests PASS, 0 WARN, post.sh: vftable slots all match retail, pk NEQ 0, ??_G = retail slot 0 (landed))
- b1 (pilot, 5): CBonusItemDef, CPhysicsDef, CMessageEventDef (CParentDefClassBase root), CHairCardDef, CSnowTrollDef: 5 RELOCATION_MATCH.
- b2 (15): 15 RELOCATION_MATCH. CCreatureStatsDef: _ALLOC exists only in the flat #else class, so the new _DEF_VIRTUALS block declares Alloc too
  (the CCreatureDef precedent). CKickableDef / CCreatureNavigationDef headers derive from CDefClassBase (RTTI: CSubDefClassBase@0): with no
  ctor declared, clang reports the implicit ctor deleted (CDefClassBase's default ctor is not reachable); new add-only
  `_SUBDEF_BASE` opt-ins wrap the class line (precedent FABLE_RETAIL_CSTEALTHDEF_SUBDEF), same 0x25-byte base.
- b3 (15): 15 RELOCATION_MATCH. CHeroCentreDef is 0x25 bytes (no own members): the pilot-form test needs pack(1) for sizeof (gen5 does it when size%4).
- b4 (15), b5 (12): all RELOCATION_MATCH; CCreatureNavigationDef (b5) uses its _SUBDEF_BASE opt-in (autocfg cannot read the wrapped class line: defines set by hand).
- b6 (7): CAugmentationDef, CBriarRoseDef, CCombatDialogueDef, CSimBuildingDef, CPerceivedThingDef, CLookDef, CCoinGameObstacleDef: 7 RELOCATION_MATCH.
  Their headers (native84 / PASS-style full models) declared the default ctor and also the copy ctor, virtual dtor and operator=; both PDBs
  (agentBEH/pdbq types dumps, gen/pdbcls.py) mark all four compiler-generated. A declared copy ctor suppresses the implicit default ctor, so a
  new add-only `_IMPLICIT_MEMBERS` opt-in (gen/wrapblock.py) wraps the special-member lines: #ifdef -> comment only, #else -> the old lines.
  ??_G then expands the implicit dtor; post.sh: ??_G = retail slot 0, vftable slots all match, pk NEQ 0.
  hdrcheck2 shows DIFF for 3 pre-existing branch macros (AUGMENTATION_PARTICLES, BRIAR_ROSE, HEARING): the #error-path artifact (cpp-err);
  identical with FABLE_RETAIL_DEF_CLASS_BASE defined (ppsame.sh, in b6/HEADERS_TOUCHED.txt).
- b7 (15): CEngineThemeDef (PASS31 header + FABLE_RETAIL_PASS22_WATER_PATCH_LOAD for EWaterType; new _ALLOC + _DEF_VIRTUALS) and 14 no-header
  rows (gen/nohdr5.py: class declared in the row on its RTTI direct-base header, Ego_r POD/enum members, T/C/G as both PDB records declare,
  no ctor, size asserted): 15 RELOCATION_MATCH. 0x0045006B CGuildMasterDef is 36 bytes, not the pool's 32 (its null tail 0x0045008B..8E
  precedes ??_G 0x0045008F): graded at 36; the manifest row needs length 36 (coordinator, at landing).
- b8 (8) [the cl "spin" in this probe was my relative-path error, see the correction below]: 5 no-header rows + CInventoryCategoryDef (Ego_r `ulong`; EInventoryCategoryIdentifier as an MS forward enum: only defined inside
  CTCInventoryTrade.h / NInventory_CTCInventoryBase.h class opt-ins) + CPlayerDef (CRGBColour member, default branch: inline empty ctor) +
  CThingSwitchDef (RTTI direct base CThingBaseDef, not the pool's family root; engine/CThingBaseDef.h with _CTOR_DECL (user-declared in both
  PDBs) and _COMPONENTS: without _COMPONENTS the gained ??1CThingBaseDef copy is a 5-byte jmp, NEQ at 0x00454B4C; with it EQ 19 bytes):
  8 RELOCATION_MATCH. One cl run of the CThingSwitchDef probe spun at 99% CPU past 120 s (my PID, killed); the same source compiled at once on
  the retry: not a compile error.
- HELD (R1 inline, not attempted): 0x0045D613 CHeroPostcardGeneratorDef (no header). Ego_r's CParentDefClassBase is 0x3D (retail 0x39), so
  Ego_r +0x3D/+0x45/+0x4D/+0x5C are retail 0x39/0x41/0x49/0x58 (push 0x5C): two C2DVector and a C3DVector packed straight after the parent.
  Needs packed (alignment-1) C2DVector (engine/C2DVector.h FABLE_RETAIL_C2DVECTOR) and C3DVector forms in the row model.
- b7/b8 comment fix: the no-header Parent-rooted rows' `Class:` note now says retail offsets = Ego_r - 4 (members declared in Ego_r order,
  size asserted); b7 / b8 regraded after the fix (23 RELOCATION_MATCH PASS, post clean). batches/final_regrade (104/104 RM PASS strict on the
  final overlay, RELSYM.txt: 0 problems) was graded just before that comment-only fix.
- Correction (b8): the "spin" of the CThingSwitchDef probe was my error, not Wine: gen/cl1.sh was given a RELATIVE out dir, so cl read
  `/Fox/...` as an input file and spun. With an absolute path it compiles at once. Gotcha: cl1.sh needs absolute paths.
- b9 (11, R3's classes, tailjmp): CHitLocationsDef, CTextureReplacementDef, CCarryingDef, CCreatureGeneratorDef, CCreatureModeDef, CFishingDef,
  CTurncoatDef, CParticleAttacherDef, CTavernGameShoveHaPennyDef, CSkeletalMorphDef, CReplaceableMeshDef: 11 RELOCATION_MATCH. Each row copies the
  #defines / includes of its landed implicit-ctor row (`delete new X` emitter) and adds only a new `_ALLOC` opt-in; no ctor declared (R1). VC7.1 /Os
  keeps the implicit ctor out of line and `jmp`s to it; the ??0 COMDAT reads EQ at the landed ctor address (pk), and so do ??_G / ??1 /
  vector dtors; vftable slots all match. (So R3's question answers itself under R1: the implicit form, no ctor-declaration opt-in.)
  hdrcheck2: CHitLocationsDef.h default=DIFF is the #error-path artifact (identical with DEF_CLASS_BASE, b9/HEADERS_TOUCHED.txt).

## R5 0x0045C5C1 CThingNoiseDef::Alloc (runs/thingnoise_implicit + batches/b10)
- engine/CThingNoiseDef.h (VIRTUAL_MODEL) spells an explicit inline `CThingNoiseDef() { }`: the landed unit 0x0045C5F6 is NOT the implicit form.
  New add-only opt-in FABLE_RETAIL_CTHINGNOISEDEF_IMPLICIT_CTOR wraps that line (both PDBs: all four special members compiler-generated).
- Unit compiled both ways (gen/cl1.sh, base flags): the same 15 defined symbols, every one byte-identical incl. relocations (comdathash: objdump -dr
  sha1). The run changes only the unit row 0x0045C5F6 (one #define + an R1 comment); the thin rows 0x00455EF0 / 0x0045C5DA are unchanged text.
- b10: the Alloc thin include row (DEF's pending_R5 form, comment updated); land it after the run.

## For the coordinator
- 0x0045006B CGuildMasterDef: the manifest / pool length 32 is short; the row is 36 bytes (b7 grades it at 36).
- R1_OPTIN follow-up (landed `_CTOR_DECL` / `_DEF_OVERRIDES` opt-ins moving to the implicit form) not attempted.
- Scope items 2 (0x013B8A98 rest) and 3 (tier-1b HLCStrawDummy, CancelUndoStat, 0x00636B70, 0x0062CBB0, held stand-in rows): not reached (context).
- Not reached in item 1: 0x0045D613 CHeroPostcardGeneratorDef (above).

## Result (summary)
| folder | rows | verdict |
|---|---|---|
| batches/b1..b8 | 92 R1 inline def Allocs (70 with a header, 22 no-header) | 92 RELOCATION_MATCH PASS strict |
| batches/b9 | R3's 11 (tailjmp, implicit ctor out of line) | 11 RELOCATION_MATCH PASS strict |
| runs/thingnoise_implicit | unit 0x0045C5F6 (+ thin 0x00455EF0 / 0x0045C5DA) onto the implicit ctor | HEAD = new (RM PASS ns + strict, same WARNs), object identical, pk 0 NEQ, land_check pre PASS |
| batches/b10 | R5 0x0045C5C1 thin Alloc row (after the run) | RELOCATION_MATCH PASS strict |
| held | 0x0045D613 CHeroPostcardGeneratorDef | not attempted (packed vector members) |
Gates on every row: clang pre-check; ctor declared 0 times (gen/ctor0.sh); post.sh (vftable slots v retail, pk_all NEQ 0, ??_G = retail slot 0);
relsym.py (undefined externals all PDB / bound; slot spellings = bindings; every ??_7 bound at the retail vftable: no table change needed);
hdrgate (pin_asserts + hdrcheck2: all pre-existing macros =same except the #error-path artifacts, ppsame IDENTICAL); macro collision grep: 0.
Overlay: 76 headers (HEADERS/), new macros = gen/blocks/*.txt names (_ALLOC, _DEF_VIRTUALS, _SUBDEF_BASE x2, _IMPLICIT_MEMBERS x7, _IMPLICIT_CTOR x1).
Tools: gen/gen5.py, mkvirt.py, mkcfg.sh, nohdr5.py, wrapblock.py, ctor0.sh, vtcheck.py, post.sh, relsym.py, grade.sh, hb.sh, hdrok.sh.
No git run by me (land_check pre runs git internally).
