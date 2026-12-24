# C_TABFN_2: 22 more functions of class tables get their PDB names

Account C kit (builder CB3), the second of its kind after C_TABFN_1. 22 rows. Two shared headers get one add-only switch each, off by default. No compiler flag changes.
Built with `respell_batch.py prep / build` (`--model`, `--hand`, `--headers`) at dbbca45a58, gated at 365040d1b7.

**Rows that are not the plain pattern.** The plain pattern is: the row drops its own class, takes the class from its shared header, and the function gets the PDB name; the body stays as it was or is written on the header's members. 8 of the 22 rows are that and nothing else (0x006B01D0 0x006B14B0 0x00705C30 0x00842C20 0x00842C30 0x00842C40 0x00865B40 0x0087FE60). These 14 have more (a row can stand in two lines):

| Rows | What else |
|---|---|
| 0x00726700 0x007FEAF0 | the shared header gets a new add-only switch |
| 0x00702B10 0x007234C0 0x00725000 0x007B2800 0x007FFD50 | the class stays in the row, on its base class from the shared header |
| 0x00744F90 0x00842C00 0x00842C50 | a made-up callee gets its proven name too |
| 0x00842C00 0x00842C50 | the function returns a `bool` now, it was `void` |
| 0x007234C0 | the argument is `long`, it was `unsigned long`; the flag tests are written in another form |
| 0x007FEAF0 | a made-up member becomes a helper in an anonymous namespace |
| 0x00726700 | calls 0x006B01D0, another row of this kit |
| 0x00870C40 0x00870C80 0x008717A0 | the class moves into the namespace `NCreatureAction`; the argument type changes |
| 0x007F2410 | was on shared classes already; the function becomes virtual |

## 1. What changes, and why

**Problem.** Each of these functions is landed and stands in a slot of a class table of Fable.exe, but under a name that no PDB has: a helper class `..._Methods`, a free function, a placeholder such as `vfunc_6`, a method that is not virtual, a wrong parameter
or a made-up name. The tables that the component and action kits will emit use the PDB names, so a link would find no function for the slot. 23 planned table rows wait for these names.

**Change.** Each function takes the name that the PDBs give to the slot. Bytes and called functions stay.

**Rows on the class's shared header (17)**

| Row | Name at HEAD | Name now | PDB | Slot | Header |
|---|---|---|---|---|---|
| 0x006B01D0 | `?ResetPosition@CTCPhysicsBase_Methods@@QAEXABVC3DVector@@@Z` | `?ResetPosition@CTCPhysicsBase@@UAEXABVC3DVector@@@Z` | Ego_r, FableWin | 31 of 0x0125D2C4 and 3 more | `CTCPhysicsBase.h` |
| 0x006B14B0 | `?HasPositiveMass@CTCPhysicsBase_Methods@@QBEJXZ` | `?IsGravityEnabled@CTCPhysicsBase@@UBE_NXZ` | Ego_r, FableWin | 39 of 0x0125D2C4 and 2 more | `CTCPhysicsBase.h` |
| 0x00705C30 | `?vfunc_6@CTCCarryable@@QAEXXZ` | `?OnInitialActivate@CTCCarryable@@UAEXXZ` | Ego_r, FableWin | 6 of 0x0123B35C | `CTCCarryable.h` |
| 0x00726700 | `?ResetPosition@CTCPhysicsNavigator_Methods@@QAEXABVC3DVector@@@Z` | `?ResetPosition@CTCPhysicsNavigator@@UAEXABVC3DVector@@@Z` | Ego_r, FableWin | 31 of 0x01266314 | `CTCPhysicsNavigator.h` |
| 0x00744F90 | `?AddCombinationBlend@CTCPerceiveThing@@QAEXPAVC3DAnimationStateAlpha@@@Z` | `?OnSetInLimbo@CTCPerceiveThing@@UAEX_N@Z` | Ego_r, FableWin | 16 of 0x012688CC | `CTCPerceiveThing.h` |
| 0x007F2410 | `?OnDie@CTCLightningOrb@@QAEXXZ` | `?OnDie@CTCLightningOrb@@UAEXXZ` | Ego_r, FableWin | 13 of 0x01240A2C | `CTCLightningOrb.h` |
| 0x007FEAF0 | `?IsActionPointOccupied@CTCSingleUserActionPoints@@QAE_NPAVCThing@@PAVC3DVector@@PAVCRightHandedSet@@J@Z` | `?IsActionPointIndexBlocked@CTCSingleUserActionPoints@@UBE_NAAVCThing@@AAVC3DVector@@AAVCRightHandedSet@@J@Z` | Ego_r, FableWin | 28 of 0x01241EAC | `CTCUserActionPointBase.h` |
| 0x00842C00 | `?PreventSneaking@CCreatureAction_PerformExpression_Methods@@QAEXXZ` | `?PreventSneaking@CCreatureAction_PerformExpression@@UBE_NXZ` | Ego_r, FableWin | 55 of 0x012743DC | `CCreatureAction_PerformExpression.h` |
| 0x00842C20 | `?CCreatureAction_PerformExpression_IsToHaveEmptyHands@@YIEPAUS@@@Z` | `?IsToHaveEmptyHands@CCreatureAction_PerformExpression@@UBE_NXZ` | Ego_r, FableWin | 36 of 0x012743DC | `CCreatureAction_PerformExpression.h` |
| 0x00842C30 | `?CCreatureAction_PerformExpression_IsToReplaceItemIfRemoved@@YIEPAUS@@@Z` | `?IsToReplaceItemIfRemoved@CCreatureAction_PerformExpression@@UBE_NXZ` | Ego_r, FableWin | 37 of 0x012743DC | `CCreatureAction_PerformExpression.h` |
| 0x00842C40 | `?CCreatureAction_PerformExpressionExtended_IsToReplaceItemIfRemoved@@YIEPAUS@@@Z` | `?IsToReplaceItemIfRemoved@CCreatureAction_PerformExpressionExtended@@UBE_NXZ` | Ego_r, FableWin | 37 of 0x012744FC | `CCreatureAction_PerformExpressionExtended.h` |
| 0x00842C50 | `?PreventSneaking@CCreatureAction_PerformExpressionExtended_Methods@@QAEXXZ` | `?PreventSneaking@CCreatureAction_PerformExpressionExtended@@UBE_NXZ` | Ego_r, FableWin | 55 of 0x012744FC | `CCreatureAction_PerformExpressionExtended.h` |
| 0x00865B40 | `?CCombatAction_GenericStrikeResponseKnockdownRecoverBase_IsOverrideableByActionOfSamePriority@@YI_NPAVCCombatAction_GenericStrikeResponseKnockdownRecoverBase@@@Z` | `?IsOverrideableByActionOfSamePriority@CCombatAction_GenericStrikeResponseKnockdownRecoverBase@@UBE_NXZ` | Ego_r, FableWin | 24 of 0x0127191C and 3 more | `CCombatAction_GenericStrikeResponseKnockdownRecoverBase.h` |
| 0x00870C40 | `?SetDataFromString@CActionEventSound@@QAE_NH@Z` | `?SetDataFromString@CActionEventSound@NCreatureAction@@MAE_NABVCCharString@@@Z` | Ego_r, FableWin | 4 of 0x0125C11C | `NCreatureActionEvents.h` |
| 0x00870C80 | `?SetDataFromString@CActionEventShot@@QAE_NH@Z` | `?SetDataFromString@CActionEventShot@NCreatureAction@@MAE_NABVCCharString@@@Z` | Ego_r, FableWin | 4 of 0x0125C13C | `NCreatureActionEvents.h` |
| 0x008717A0 | `?Dispatch@CActionEventExplosion@@QAEXABVCCreatureActionBase@@@Z` | `?Dispatch@CActionEventExplosion@NCreatureAction@@UAEXAAVCCreatureActionBase@@@Z` | Ego_r, FableWin | 1 of 0x0125C154 | `NCreatureActionEvents.h` |
| 0x0087FE60 | `?GetAnimationTransitionInTime@CCreatureAction_StabbedToDeath_Methods@@QAEHXZ` | `?GetAnimationTransitionInTime@CCreatureAction_StabbedToDeath@@UBEJXZ` | FableWin, one PDB | 8 of 0x01277B74 | `CCreatureAction_StabbedToDeath.h` |

**Rows that keep a class in the row (5)**

These rows had a class of this name of their own at HEAD already. It now derives from the base class in its shared header and declares the virtual functions of the FableWin.pdb record; no row gets a class model that it did not have.

| Row | Name at HEAD | Name now | PDB | Slot | Why not the header |
|---|---|---|---|---|---|
| 0x00702B10 | `?vfunc_6@CTCDayOrNightOnlySupport@@QAEXXZ` | `?OnInitialActivate@CTCDayOrNightOnlySupport@@UAEXXZ` | Ego_r, FableWin | 6 of 0x01264D3C | `CTCDayOrNightOnlySupport.h` does not declare this function |
| 0x007234C0 | `?SetInteractionFlags@CTCPhysicsStandard@@UAEXK@Z` | `?SetInteractionFlags@CTCPhysicsStandard@@UAEXJ@Z` | Ego_r, FableWin | 43 of 0x01265F84 and 2 more | `CTCPhysicsStandard.h` does not declare this function |
| 0x00725000 | `?SetForcedMoveToPos@CTCPhysicsControlled@@QAEXABVC3DVector@@_N@Z` | `?SetForcedToMovePos@CTCPhysicsControlled@@UAEXABVC3DVector@@_N@Z` | Ego_r, FableWin | 34 of 0x0126616C | no header has the class in this form: `CTCPhysicsControlled.h` does not declare this function |
| 0x007B2800 | `?OnSerialise@CTCStealableItemLocation@@QAEXPAVCPersistContext@@J@Z` | `?OnSerialise@CTCStealableItemLocation@@UAEXAAVCPersistContext@@_N@Z` | Ego_r, FableWin | 1 of 0x0123C65C | no header has the class |
| 0x007FFD50 | `?vfunc_29@CTCGatherPointBuilding@@QAEXXZ` | `?Init@CTCGatherPointBuilding@@MAEXXZ` | Ego_r, FableWin | 29 of 0x01242264 | no header has the class |

**What the functions are.** Five names say something else than before, and one argument changes its type:
- 0x00744F90 was `AddCombinationBlend` with an animation state as argument. It is `CTCPerceiveThing::OnSetInLimbo(bool)`: it calls `ResetPerceptionVariables` 0x00744DB0, then `CTCBase::OnSetInLimbo` 0x00686910.
- 0x006B14B0 was `HasPositiveMass`. It is `CTCPhysicsBase::IsGravityEnabled() const`, true when the mass of the physics def is above zero.
- 0x007FEAF0 was `IsActionPointOccupied`. It is `IsActionPointIndexBlocked`, with references where pointers stood.
- 0x00842C00 and 0x00842C50, `PreventSneaking`, were `void` and called a made-up `Assign`. They return a `bool`: `PExpressionDef->ScriptName != "Expression_Picklock"`, through `CDefString::operator!=` 0x005FA740.
- 0x008717A0, `CActionEventExplosion::Dispatch`, had a const argument and no namespace. The PDBs have `CCreatureActionBase&` and `NCreatureAction`.

- 0x007234C0, `SetInteractionFlags`, took an `unsigned long`; both PDBs have `long`. The flag tests are written `(flags & 0x40) != 0` where they were `(flags >> 6) & 1`: with a signed argument a shift would compile to `sar`, and Fable.exe has `shr`.

**Callees.** Two made-up callee names go with the old class models: `helperB` in 0x00744F90 is `?OnSetInLimbo@CTCBase@@UAEX_N@Z` (0x00686910), `Assign` in 0x00842C00 and 0x00842C50 is `??9CDefString@@QBE_NPBD@Z` (0x005FA740). Their lines in `reloc_bindings.tsv` had only these rows.

**The caller, 0x00726700.** `CTCPhysicsNavigator::ResetPosition` called 0x006B01D0 under the old name `?ResetPosition@CTCPhysicsBase_Calls@@QAEXABVC3DVector@@@Z`; it calls the new one now. It stands in a class table itself and gets its own PDB name too. No other landed row calls one of the 22: Fable.exe has one direct call, this one, and `reloc_bindings.tsv` one line.

**Headers.** Two switches, off by default. Counted at 977f866ed7, 10 landed rows see `CTCPhysicsNavigator.h` and 34 see `CTCUserActionPointBase.h`; with the switches off none of these rows gets another preprocessed text.
- `engine/CTCPhysicsNavigator.h`, `FABLE_RETAIL_CTCPHYSICSNAVIGATOR_VTABLE`: the 11 virtual functions that the class overrides, in the order of its table 0x01266314, all public. 0x00726700 sets it. Without the switch the header declares three of them, as before.
- `engine/CTCUserActionPointBase.h`, `FABLE_RETAIL_CTCSINGLEUSERACTIONPOINTS_VTABLE`: the four virtual functions that `CTCSingleUserActionPoints` overrides, in the order of its table 0x01241EAC, all public. 0x007FEAF0 sets it, with the existing `FABLE_RETAIL_VISITED_CTCUSERACTIONPOINTBASE_PASS32` for the base's slot 28.
The declarations agree in both PDBs. The destructor is the compiler's in both classes and stays undeclared.

**0x007FEAF0** had `FindFirstCreature` as a member of its local class. It is a helper that retail has inline and not a member in the PDBs, so it stands in an anonymous namespace now and takes the world as argument.

**Records.** `ORACLE_EDITS.tsv`: the candidate list's name of the six rows where it was a stand-in. `DESCRIPTIVE.tsv`: the lines of the three made-up names that are gone (0x00725000, 0x00744F90, 0x007FEAF0). `SELF_SYMBOLS.tsv`, `RENAME.tsv`: the new names.

**Tests.** Eight tests that named the old function use the new names; what they check is the same. In 0x00842C00 and 0x00842C50 the test still links the row's own object; it takes the class from the shared header now and defines `CDefString::operator!=` where the made-up `Assign` stood.

**Comments.** Every row has a `// Leaf:` comment with the full new name.

## 2. Evidence

- **Slots**: every address stands in the slot that `rebuild/manifest/rtti-vtables-full.tsv` gives for it (table above).
- **Names**: 21 of the 22 stand in Ego_r.pdb and FableWin.pdb, 1 in FableWin.pdb only. `pdb_sig_check.py` on `HAND.tsv`: 0 names with another PDB signature.
- **Bytes**: every row's own function equals Fable.exe.
- Checks before the gate, with the kit applied at 5ab56daab9: pre-check PASS; step 4: 22 of 22 rows; step 4c: 48 references, 0 BAD; step 4d: 22 rows, 0 differ; step 6b: exit code 0, 0 clashes; step 7b (link of the owners' new objects): 0 symbols defined twice that HEAD does not have.
- Class tables, gate step 6: 22 OK. Behaviour tests, `logs/kit_tests.log`: 22 rows, 0 not PASS.

## 3. Counts by list entry

- None of the 22 is in `ROWS_TABLES_B.tsv`; they are the functions that its table rows need. No entry is closed by this kit alone.

## 4. Not checked, and left out

Seven more functions of this kind keep their old names. Three need a declaration in a shared header and come with the next small kit; four are rows that account A holds:

| Row | Name to come | What it needs |
|---|---|---|
| 0x005D9380 | `?OnCreate@CTCInventoryItem@@UAEXXZ` | `virtual void OnCreate();` (public, both PDBs) in `engine/CTCInventoryItem.h` |
| 0x005D9BF0 | `?OnSerialise@CTCInventoryItem@@UAEXAAVCPersistContext@@_N@Z` | `virtual void OnSerialise(CPersistContext&, bool);` (public, both PDBs) in `engine/CTCInventoryItem.h` |
| 0x00871250 | `?Dispatch@CActionEventCameraShake@NCreatureAction@@UAEXAAVCCreatureActionBase@@@Z` | `const CThingCreatureBase* GetPCreature() { return PCreature.GetPointer(); }` (public, not const, inline) in `engine/CCreatureActionBase.h`. FableWin.pdb has `?GetPCreature@CCreatureActionBase@@QAEPBVCThingCreatureBase@@XZ`; Ego_r.pdb has no symbol of it, as with other inline functions |
| 0x006922E0 | `?GetHook@CActionEventRemoveObject@NCreatureAction@@UBE?AVCCharString@@XZ` | the row, held by A |
| 0x00812EB0 | `?ActivateMember@CTCCreatureGroup@@UAE_NPBVCThingAICreature@@@Z` | the row, held by A |
| 0x00813860 | `?RemoveMember@CTCCreatureGroupTag@@UAE_NPBVCThingAICreature@@@Z` | the row, held by A |
| 0x008138A0 | `?DeactivateMember@CTCCreatureGroupTag@@UAE_NPBVCThingAICreature@@@Z` | the row, held by A |

- The first three are the rows of C_TABFN_3.
- The table rows that wait for these seven stay out of the component kits too.
- 0x007F2410 keeps two copies that differ from their landed functions, as at HEAD (table below).
- No landed thin row includes one of the 22 rows, so no other row is compiled again with this kit.
- The order of functions in a linked image was not looked at.

## Used copies that call a name without a home (NONAME, `usedcopies.py`)

None in the rows of this kit.

## Copies that differ from their landed function at HEAD already

The kit changes none of these 2 copies. They come from classes in the rows that this kit does not touch; what they do differently was not run. 0 of them are used: a class table or a function of the same object refers to them, so they remain open work (last column). Nothing refers to the other 2.

| Copy | Landed function | Rows | Used (open work) in |
|---|---|---|---|
| `??1?$CDefPointer@VCDefClassBase@@@@QAE@XZ` | 0x0048550C | 1: 0x007F2410 | none |
| `?Release@?$CDefPointer@VCDefClassBase@@@@QAEXXZ` | 0x00485033 | 1: 0x007F2410 | none |

## Landing
- Queue subject: `land: 22 more functions of class tables get their PDB names (C_TABFN_2)`
- Body: `These functions stand in class tables of Fable.exe but were landed under names that no PDB has, so no table could find them. They take the names of Ego_r.pdb and FableWin.pdb; 17 of them now use their class's shared header, two through a new add-only switch. No function changes a byte.`
