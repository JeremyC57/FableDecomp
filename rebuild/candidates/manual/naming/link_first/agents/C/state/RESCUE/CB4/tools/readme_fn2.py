# readme_fn2.py: README draft of C_TABFN_2 ($L/readme_fn2.md)
import os,csv
W=os.environ['W']; L=os.environ['L']; I=L+'/in/C_TABFN_2/'
H=[l.split('\t') for l in open(I+'HAND.tsv').read().splitlines()[1:]]
N={a[0]:(a[1],a[2]) for a in H if a[0]==a[3]}; slot={}
for l in open(os.environ['S']+'/wt_cb4_t/rebuild/manifest/rtti-vtables-full.tsv'):
    c=l.split('\t'); slot.setdefault(c[3],[]).append((c[0],c[1],c[2]))
eg=open(W+'/ghidra_out/egor_pdb_names.tsv',errors='replace').read(); fw=open(W+'/ghidra_out/fablewin_pdb_names.tsv',errors='replace').read()
SH='006b01d0 006b14b0 00705c30 00726700 00744f90 007f2410 007feaf0 00842c00 00842c20 00842c30 00842c40 00842c50 00865b40 00870c40 00870c80 008717a0 0087fe60'.split()
LOC={'00702b10':'`CTCDayOrNightOnlySupport.h` does not declare this function','007234c0':'`CTCPhysicsStandard.h` does not declare this function','00725000':'no header has the class in this form: `CTCPhysicsControlled.h` does not declare this function','007b2800':'no header has the class','007ffd50':'no header has the class'}
HD={'006b01d0':'CTCPhysicsBase.h','006b14b0':'CTCPhysicsBase.h','00705c30':'CTCCarryable.h','00726700':'CTCPhysicsNavigator.h','00744f90':'CTCPerceiveThing.h','007f2410':'CTCLightningOrb.h','007feaf0':'CTCUserActionPointBase.h','00842c00':'CCreatureAction_PerformExpression.h','00842c20':'CCreatureAction_PerformExpression.h','00842c30':'CCreatureAction_PerformExpression.h','00842c40':'CCreatureAction_PerformExpressionExtended.h','00842c50':'CCreatureAction_PerformExpressionExtended.h','00865b40':'CCombatAction_GenericStrikeResponseKnockdownRecoverBase.h','00870c40':'NCreatureActionEvents.h','00870c80':'NCreatureActionEvents.h','008717a0':'NCreatureActionEvents.h','0087fe60':'CCreatureAction_StabbedToDeath.h'}
X=lambda r:'0x'+r.upper()
def pdb(n):
    a=[p for p,t in(('Ego_r',eg),('FableWin',fw)) if n in t]; return ', '.join(a)+(', one PDB' if len(a)==1 else '')
def sl(r):
    d={}
    for c,v,s in slot[r]: d.setdefault(s,[]).append('0x'+v.upper())
    return '; '.join(f'{s} of '+(v[0] if len(v)==1 else f'{v[0]} and {len(v)-1} more') for s,v in d.items())
def tab(rs,last): return ''.join(f'| {X(r)} | `{N[r][0]}` | `{N[r][1]}` | {pdb(N[r][1])} | {sl(r)} | {last(r)} |\n' for r in rs)
wait=set()
for l in open(L+'/uc/wants.tsv'):
    c=l.rstrip('\n').split('\t')
    if c[0] in N: wait|=set(c[-1].split())
one=sum('one PDB' in pdb(n) for _,n in N.values())
assert set(SH)|set(LOC)==set(N) and len(N)==22
t=f'''# C_TABFN_2: 22 more functions of class tables get their PDB names

Account C kit (builder CB3), the second of its kind after C_TABFN_1. 22 rows. Two shared headers get one add-only switch each, off by default. No compiler flag changes.
Built with `respell_batch.py prep / build` (`--model`, `--hand`, `--headers`) at BASESHA, gated at GATEDSHA.

## 1. What changes, and why

**Problem.** Each of these functions is landed and stands in a slot of a class table of Fable.exe, but under a name that no PDB has: a helper class `..._Methods`, a free function, a placeholder such as `vfunc_6`, a method that is not virtual, a wrong parameter
or a made-up name. The tables that the component and action kits will emit use the PDB names, so a link would find no function for the slot. {len(wait)} planned table rows wait for these names.

**Change.** Each function takes the name that the PDBs give to the slot. Bytes and called functions stay.

**Rows on the class's shared header ({len(SH)})**

| Row | Name at HEAD | Name now | PDB | Slot | Header |
|---|---|---|---|---|---|
{tab(SH,lambda r:'`'+HD[r]+'`')}
**Rows that keep a class in the row ({len(LOC)})**

These rows had a class of this name of their own at HEAD already. It now derives from the base class in its shared header and declares the virtual functions of the FableWin.pdb record; no row gets a class model that it did not have.

| Row | Name at HEAD | Name now | PDB | Slot | Why not the header |
|---|---|---|---|---|---|
{tab(sorted(LOC),lambda r:LOC[r])}
**What the functions are.** Five names say something else than before:
- 0x00744F90 was `AddCombinationBlend` with an animation state as argument. It is `CTCPerceiveThing::OnSetInLimbo(bool)`: it calls `ResetPerceptionVariables` 0x00744DB0, then `CTCBase::OnSetInLimbo` 0x00686910.
- 0x006B14B0 was `HasPositiveMass`. It is `CTCPhysicsBase::IsGravityEnabled() const`, true when the mass of the physics def is above zero.
- 0x007FEAF0 was `IsActionPointOccupied`. It is `IsActionPointIndexBlocked`, with references where pointers stood.
- 0x00842C00 and 0x00842C50, `PreventSneaking`, were `void` and called a made-up `Assign`. They return a `bool`: `PExpressionDef->ScriptName != "Expression_Picklock"`, through `CDefString::operator!=` 0x005FA740.
- 0x008717A0, `CActionEventExplosion::Dispatch`, had a const argument and no namespace. The PDBs have `CCreatureActionBase&` and `NCreatureAction`.

**The caller, 0x00726700.** `CTCPhysicsNavigator::ResetPosition` called 0x006B01D0 under the old name `?ResetPosition@CTCPhysicsBase_Calls@@QAEXABVC3DVector@@@Z`; it calls the new one now. It stands in a class table itself and gets its own PDB name too. No other landed row calls one of the 22: Fable.exe has one direct call, this one, and `reloc_bindings.tsv` one line.

**Headers.** HDRLINE
- `engine/CTCPhysicsNavigator.h`, `FABLE_RETAIL_CTCPHYSICSNAVIGATOR_VTABLE`: the 11 virtual functions that the class overrides, in the order of its table 0x01266314, all public. 0x00726700 sets it. Without the switch the header declares three of them, as before.
- `engine/CTCUserActionPointBase.h`, `FABLE_RETAIL_CTCSINGLEUSERACTIONPOINTS_VTABLE`: the four virtual functions that `CTCSingleUserActionPoints` overrides, in the order of its table 0x01241EAC, all public. 0x007FEAF0 sets it, with the existing `FABLE_RETAIL_VISITED_CTCUSERACTIONPOINTBASE_PASS32` for the base's slot 28.
The declarations agree in both PDBs. The destructor is the compiler's in both classes and stays undeclared.

**0x007FEAF0** had `FindFirstCreature` as a member of its local class. It is a helper that retail has inline and not a member in the PDBs, so it stands in an anonymous namespace now and takes the world as argument.

**Records.** `ORACLE_EDITS.tsv`: the candidate list's name of the six rows where it was a stand-in. `DESCRIPTIVE.tsv`: the lines of the three made-up names that are gone (0x00725000, 0x00744F90, 0x007FEAF0). `SELF_SYMBOLS.tsv`, `RENAME.tsv`: the new names.

**Tests.** Eight tests that named the old function use the new names; what they check is the same. In 0x00842C00 and 0x00842C50 the test still links the row's own object; it takes the class from the shared header now and defines `CDefString::operator!=` where the made-up `Assign` stood.

**Comments.** Every row has a `// Leaf:` comment with the full new name.

## 2. Evidence

- **Slots**: every address stands in the slot that `rebuild/manifest/rtti-vtables-full.tsv` gives for it (table above).
- **Names**: {22-one} of the 22 stand in Ego_r.pdb and FableWin.pdb, {one} in FableWin.pdb only. `pdb_sig_check.py` on `HAND.tsv`: 0 names with another PDB signature.
- **Bytes**: every row's own function equals Fable.exe.
- Checks before the gate, with the kit applied at PREBASE: STEPS
- Class tables, gate step 6: STEP6. Behaviour tests, `logs/kit_tests.log`: TESTLINE.

## 3. Counts by list entry

- None of the 22 is in `ROWS_TABLES_B.tsv`; they are the functions that its table rows need. No entry is closed by this kit alone.

## 4. Not checked, and left out

Seven more functions of this kind keep their old names. Each needs a header or a row that account A holds:

| Row | Name to come | What it needs |
|---|---|---|
| 0x005D9380 | `?OnCreate@CTCInventoryItem@@UAEXXZ` | `virtual void OnCreate();` (public, both PDBs) in `engine/CTCInventoryItem.h` |
| 0x005D9BF0 | `?OnSerialise@CTCInventoryItem@@UAEXAAVCPersistContext@@_N@Z` | `virtual void OnSerialise(CPersistContext&, bool);` (public, both PDBs) in `engine/CTCInventoryItem.h` |
| 0x00871250 | `?Dispatch@CActionEventCameraShake@NCreatureAction@@UAEXAAVCCreatureActionBase@@@Z` | `const CThingCreatureBase* GetPCreature() {{ return PCreature.GetPointer(); }}` (public, not const, inline) in `engine/CCreatureActionBase.h`. FableWin.pdb has `?GetPCreature@CCreatureActionBase@@QAEPBVCThingCreatureBase@@XZ`; Ego_r.pdb has no symbol of it, as with other inline functions |
| 0x006922E0 | `?GetHook@CActionEventRemoveObject@NCreatureAction@@UBE?AVCCharString@@XZ` | the row, held by A |
| 0x00812EB0 | `?ActivateMember@CTCCreatureGroup@@UAE_NPBVCThingAICreature@@@Z` | the row, held by A |
| 0x00813860 | `?RemoveMember@CTCCreatureGroupTag@@UAE_NPBVCThingAICreature@@@Z` | the row, held by A |
| 0x008138A0 | `?DeactivateMember@CTCCreatureGroupTag@@UAE_NPBVCThingAICreature@@@Z` | the row, held by A |

- The table rows that wait for these seven stay out of the component kits too.
OLDLINE
- The order of functions in a linked image was not looked at.

## Landing
- Queue subject: `land: 22 more functions of class tables get their PDB names (C_TABFN_2)`
- Body: `These functions stand in class tables of Fable.exe but were landed under names that no PDB has, so no table could find them. They take the names of Ego_r.pdb and FableWin.pdb; {len(SH)} of them now use their class's shared header, two through a new add-only switch. No function changes a byte.`
'''
open(L+'/readme_fn2.md','w').write(t); print(len(wait),one)
