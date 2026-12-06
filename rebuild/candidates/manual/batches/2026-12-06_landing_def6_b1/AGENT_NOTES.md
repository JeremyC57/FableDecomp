# Agent DEF6 (2026-12-06): the def lane's last tier-1 / 1b rows (worktree $S/w23/wt_DEF6, HEAD 36c8480510; include closure checked v repo e956cc1136)

## Result
| folder | rows | verdict |
|---|---|---|
| batches/b1 | 0x00433080 CFrontEndDef::Alloc, 0x00432E00 NUISystem::CUIIconsDef::Alloc, 0x0045D613 CHeroPostcardGeneratorDef::Alloc | 3 RELOCATION_MATCH PASS strict |
| batches/b2 | 0x008F5D40 NHitLocationCodelets::HLCStrawDummy, 0x0056E974 CancelUndoStat | 2 RELOCATION_MATCH PASS strict (+1 TABLE_CHANGES add, 1 descriptive name) |
| batches/b3 | 0x0062A050 CWorld::EAChargeUpWillSpell, 0x0062C570 CWorld::EAControlledCreatureLightning | 2 RELOCATION_MATCH PASS strict |
| batches/b4 | 0x00636B70 CPlayer::InitModePCProjectileWeaponThirdPersonAiming | 1 RELOCATION_MATCH PASS strict |
Gates on every row: clang pre-check; strict headers + strict leaf vland; post.sh pk_all NEQ 0 (all rows); relsym.py 0 problems; vtgate.py (coordinator
ruling 9: every ??_7 slot relocation a PDB-set / bound / landed-Leaf / ??_G / ??_E name) 0 unbound; vtcheck 0 mismatch + ??_G bytes = retail slot 0 (b1);
ctor0 = 0 (b1, R1); include closure (gen/inclosure_now.txt): every reached header = repo e956cc1136 except my overlay CFrontEndDef.h; hdrcheck2:
CFrontEndDef.h default=same, every pre-existing macro =same. calleecheck2.py: every callee bound / landed under our spelling, except the Leaf-line
short forms (0x009FBEC0 `??0CResource`, 0x00789B30 `ResetProjectileWeaponMode`: cosmetic, the landed self is the PDB spelling) and the three
b1 vftable slot rows in NAME_FIXES (RULINGS_NEEDED line 1).

## Recipes learned
- /O2 Parent-rooted inline def Allocs in the def-manager TU (0x00432xxx..0x00434xxx: CResource ctor call + the CDefClassBase / CParentDefClassBase
  field stores inlined): copy the landed CUIMiscThingsDef ctor 0x004304E0's switches: FABLE_RETAIL_CPARENTDEFCLASSBASE + _DEF_CLASS_BASE_CTORS +
  _CVECTORMAP_CTOR + FABLE_PDCB_TYPED_MEMBERS (after including engine/CDefString.h and engine/CVectorMap.h). Without TYPED_MEMBERS the +0x25..+0x36
  stores vanish. No size pragma (`add esp,4`).
- CFrontEndDef: ~CFrontEndDef is user-declared in both PDBs and inline (retail ??_G 0x00431E40 expands it), so the new add-only opt-in
  FABLE_RETAIL_CFRONTENDDEF_ALLOC carries an inline `virtual ~CFrontEndDef() { }` body (not a declaration only): an out-of-line declaration would turn
  ??_G into a call. It also declares Alloc / Copy; use it with the existing _TRANSFER and _HP28_DECLS opt-ins. The vftable slot 0 relocation is
  ??_E (a weak external aliased to ??_G, scl 105): normal VC7.1, the link resolves it to ??_G.
- CHeroPostcardGeneratorDef: C2DVector and C3DVector are `packed` in both PDBs' type records; the class itself is not. C2DVector through its
  FABLE_RETAIL_C2DVECTOR packed form, C3DVector.h included under pack(1) (landed operator= 0x0045D5D3 does the same): members at +0x39/+0x41/+0x49,
  float at +0x58, sizeof 0x5C. The R1 implicit ctor COMDAT reads EQ at retail 0x0045686D.
- HLCStrawDummy: GetTC expanded returns the bit test, so `if (thing.GetTC(...)) { ... }` gives retail's early `je` to the epilogue. The counter
  0x013BAFF0 (only two references, both here, zero-initialised) is a function-local static (descriptive name; TABLE_CHANGES add).
- CancelUndoStat = CancelUndoAbility 0x0056E866 byte for byte (relocations aside); the shared NUISystem headers (CComponent / CObservable / CManager /
  CYesNo) reproduce it as is.
- CWorld EA rows: the old CPlayerGui +0xF6 / +0xFD blocker is gone (CSubtitleRenderer IsDisplayingText / IsInCutscene + CPlayerGui::GetSubtitleRenderer
  in the shared headers). `GetPlayer(n)->HasMode(47)` as one expression pushes 47 before the GetPlayer call: a named CPlayer* local gives retail's
  order (DEF4's note, again). ResetProjectileWeaponMode is declared only in CTCHeroRangedAttacks.h's FABLE_RETAIL_FIRE_RANGED_WEAPON model.
- gen/bytecmp.py: raw COFF-function v retail byte compare with relocation fields masked (objdump desyncs on some objects; this does not).

## Held / not authored (scope item 1)
- 0x0062AE50, 0x0062CA20, 0x0062D190, 0x0062D3D0, 0x0062BB70, 0x0062B8E0, 0x0062B5B0, 0x0062A180: callees landed under pointer-form or stand-in
  spellings in BEH's CCreatureAction / CCombatAction set (NAME_FIXES.tsv, HEADER_REQUESTS.tsv). 0x009F17A0 is no longer a blocker (landed as
  ?GetDataPackage@CGameEvent@@QBEXPAVCGameEventDataPackage@@@Z, the table spelling).
- 0x0062AA70 / 0x0062AB00: the action ctors 0x0062D7F0 / 0x0062D740 have landed (StopSneaking / StartSneaking, reference form), but 0x00746EB0
  (`return !Owner->(0x0085EF70)()` on the CTCStealth TC 54) is unlanded and unnamed (the manifest's EditWorldUpdate label does not fit the bytes).
- 0x00404C70: vendor IME callees (RULINGS_NEEDED). 0x0062CBB0: GetAllThings instance 0x0062E840 unlanded.
- 0x00636B70 (b4): the header-based InitMode form (landed InitModeBerserk 0x006338D0's switches + CThing / CTCCreatureModeManager / CTCCarrying
  headers, FABLE_RETAIL_CPLAYER_AGGRESSIVEMODE, CTCCARRYING_PLAYERHIT_PASS26) matched on the first compile; GetTC out pointers zero-initialised.

## Not reached (context)
- 0x0062CBB0 EATempWorldEventForWhateverYouWant: 0x0062E840 GetAllThings has landed now (Leaf line short form `GetAllThings`), so it is
  authorable: 673 bytes, 202 instructions, 17 distinct callees (CCharString x4, GetAllThings, CThingAICreature::Create path); the next row to take.
- Scope item 3 (0x013B8A98 rest, 0x013B8AAC) and item 4 (R1 follow-up over R1_OPTIN_LIST.tsv's 62 landed opt-ins): not started. No runs, so no
  land_check pre (batches of new rows only).

## Tools (gen/)
DEF5's set retargeted (grade.sh now runs vtgate.py; post.sh takes the leaf from the row's `// Leaf:` line), plus bytecmp.py, vtgate.py (ruling 9),
calleecheck2.py (callee spelling v the landed row at the bound address), inclosure.sh (DEF4's, retargeted), mkb.py (rows.tsv + payload from src/test).
No git run by me.

## For the coordinator
- 0x013BAFF0 (b2 static): beyond .data's raw end 0x013B8000, inside its virtual size (to 0x0143E9A4): zero-initialised (checked from the PE header).
- 0x013B8B04 carries two table spellings: ?g_pUndoYesNoDialog@@3PAVCComponent@NUISystem@@A (witness 0x00570009) and ...PAVCYesNo@NUISystem@@A
  (witness 0x0056E866); b2's CancelUndoStat adds a second emitter of the CYesNo* one (the sibling CancelUndoAbility's spelling; CYesNo is right by use:
  SetNoCallBack is a CYesNo virtual). One address, one name: the CComponent* line should go when 0x00570009 is respelled.
- Held item-1 rows: HELD.tsv.
