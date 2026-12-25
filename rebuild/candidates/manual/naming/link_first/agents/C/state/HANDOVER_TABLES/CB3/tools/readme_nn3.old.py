import os,re
L=os.environ['L']+'/';os.chdir(os.environ['W']);U=lambda a:'0x'+a.upper()
F=[l.rstrip('\n').split('\t') for l in open(L+'nv/n3/facts.tsv')]
VT={}
for l in open('rebuild/manifest/rtti-vtables-full.tsv',errors='replace'):
    c=l.rstrip('\n').split('\t')
    for f in F:
        if any(x.lower().replace('0x','').zfill(8)==f[0] for x in c): VT.setdefault(f[0],[]).append(c)
TH=[f for f in F if f[1]!='own'];G=[f for f in TH if f[7].startswith('??_G')];D=[f for f in TH if f[7].startswith('??1')];O=[f for f in F if f[1]=='own']
assert (len(G),len(D),len(O))==(17,5,6),(len(G),len(D),len(O))
tab=''
for f in G:
    v=[c for c in VT.get(f[0],[]) if c[2]=='0' or f[0]=='00a87120']; assert v,f
    tab+=f"| {U(f[0])} | `{f[8]}` | `{f[7]}` | {f[3].replace('+',', ')} | {f[4].replace('+',', ') or '-'} | {', '.join(U(c[1]) for c in v)} | {U(f[1])} | {f[2]} |\n"
dt=''.join(f"| {U(f[0])} | `{f[8]}` | `{f[7]}` | {f[3].replace('+',', ')} | {U(f[1])} | {f[2]} |\n" for f in D)
P=sorted({f[1] for f in TH})
open(L+'readme_nn3.md','w').write(f"""# C_NONAME_3: destructors and deleting destructors of 15 classes under their PDB names

Account C kit (builder CB3). 38 rows and 3 shared headers; no compiler flag changes. Built with `respell_batch.py prep / build` (`--model`, `--hand`, `--headers`) at BASESHA, gated at GATEDSHA.

**1. Six homes go from strong to pick-any: 0x00453E51 0x004D97CE 0x00710900 0x008FDDAA 0x008FE880 0x009825C0** (`HOME_CHANGE.tsv`). The original compiler wrote these six destructors, and a function that the compiler writes is a pick-any function. The four conditions of `EXTRA_RULES.md` (2026-12-19) hold for each of them:

- The type records of Ego_r.pdb and of FableWin.pdb both flag the destructor as compiler-generated (attribute 107).
- The bytes in Fable.exe store no class table of the class itself, only those of its bases. A destructor written by hand stores its own first.
- The implicit form gives the bytes and the calls of Fable.exe.
- The name is a PDB name: both PDBs for 0x00453E51, 0x004D97CE and 0x008FE880; FableWin.pdb only (one PDB) for 0x00710900, 0x008FDDAA and 0x009825C0.

**2. 0x00A87140 stays a strong function.** Both PDBs flag `~CPhysicsFacesSegmentLeaf` as written by hand, and it stores its own class table. The row has `__declspec(noinline)`, for a measured reason: without it the row's object also holds a copy of the deleting destructor 0x00A87120 with this destructor expanded in it, 45 bytes against 30 in Fable.exe, where 0x00A87120 calls 0x00A87140. The function itself keeps its bytes either way.

**3. The kind of two other homes does not change.** 0x0071EE70 is pick-any at HEAD and after the kit (an explicit template instantiation). 0x00811BE0 is strong at HEAD and after the kit (`~CEventHitBase`, written by hand in both PDBs).

**4. Thin rows of the edited constructor rows.** Eight rows outside the kit include a row that this kit edits, so their objects are compiled from changed text: 0x008FD288 includes 0x008FE862; 0x0097E140, 0x0097E270, 0x0097E2D0, 0x0097E380, 0x0097E890, 0x0097EC00 and 0x009804A0 include 0x00981410. JOINED

**5. Three rows were added for the search before the build: 0x00A3BF10, 0x0070CAD0, 0x0070CC70.**

- 0x00A3BF10 (`C3DAnimationBlendState::CreateInterpolate`) writes the class table of `C3DAnimationTransitionState`, and its copy of the deleting destructor 0x007108E0 had the destructor expanded (47 bytes). Fable.exe calls it (30 bytes). Cure: the existing switch that declares 0x00710900. The copy equals Fable.exe now, and nothing else in the object changes.
- 0x0070CAD0 and 0x0070CC70 called the constructor 0x00A3BE70 by the name that this kit takes away. They had their own pointer and state classes and are on `engine/CAnimSet.h` now, with its existing switches. Their own names were wrong too: 0x0070CAD0 is `?GetStartMeshAnim@CAnimSet@@QBE?AV?$CIVCountedPointer@VC3DAnimationStateBase@@@@XZ` (was GetLastMeshAnim), 0x0070CC70 is `?GetEndMeshAnim@CAnimSet@@...` with the same type (was GetStartMeshAnim). Ego_r.pdb and FableWin.pdb both have the pair, Start before End, as the two addresses stand here; 0x0070CAD0 reads +0x20 (`LastPercentageComplete`) and the previous alpha, 0x0070CC70 reads +0x1C (`CurrentPercentageComplete`) and the current alpha. So the name GetStartMeshAnim moves from 0x0070CC70 to 0x0070CAD0. The old name of 0x0070CAD0 was a made-up one, and its line leaves `descriptive_names.tsv`. Fable.exe has no direct call of either.

## 1. What changes, and why

**Problem.** The 17 deleting destructors stand in the class tables of their classes, but they were landed as functions with made-up names. The destructors that they call had made-up names too, several of them of another class (0x00453E51 was `CAIStateGroup_HoverWanderAroundThing_dtor`, 0x00710900 was `~CHitLocation`). A link needs the real names, because the class tables name them.

**Change.** Each class takes its PDB names, and where the constructor's object holds the function already, the row includes the constructor's source and has no code of its own.

**17 deleting destructors, now thin rows of the constructor.** The column "`??_E` in" names the PDBs that have the vector form of the same function; Fable.exe has one function for both. The function is slot 0 of the class table, except 0x00A87120: slot 3, because the destructor is not the first virtual function of that class.

| Row | Name at HEAD | Name now | PDB | `??_E` in | Class table | Row it includes | Bytes |
|---|---|---|---|---|---|---|---|
{tab}
**5 destructors that the compiler writes, now thin rows of the constructor.**

| Row | Name at HEAD | Name now | PDB | Row it includes | Bytes |
|---|---|---|---|---|---|
{dt}
**6 rows with their own code:**

- 0x00710900 `??1C3DAnimationTransitionState@@UAE@XZ` (was `??1CHitLocation@@QAE@XZ`): on `engine/C3DAnimationTransitionState.h` with its existing switch. The destructor is implicit now. It has the same bytes as before, and the deleting destructor 0x007108E0 of the class calls it.
- 0x0071EE70 `??1?$CCountedPointer@VCMeshMorphSet@CTCAppearanceMorphBase@@@@QAE@XZ` (was the same template over an unproven class). Proof: FableWin.pdb has the name, and Ego_r.pdb's member record of `CTCSimpleAppearanceMorph` has this type at +0x0C. The only caller, 0x007276D0, passes exactly `this` + 0x0C (0x007276D3).
- 0x00811BE0 `??1CEventHitBase@NEntityEvents@@UAE@XZ` (was the same without `virtual`): on `engine/NEntityEvents_CEventHitBase.h`.
- 0x0083AF30 `??0CEventHitBy@NEntityEvents@@QAE@ABVCHitParameters@@@Z` (was outside the namespace and took a pointer): on `engine/NEntityEvents_CEventHitBy.h`. Its class table is 0x01272FA8.
- 0x00A3BE70, the constructor of `C3DAnimationTransitionState`: its two parameters are `const CIVCountedPointer<C3DAnimationStateBase>&` in both PDBs; the row had a class of its own for them.
- 0x00A87140 `??1CPhysicsFacesSegmentLeaf@@MAE@XZ` (was `CPhysicsFacesSegmentLeaf_Retail`, public): on `engine/CPhysicsFacesSegmentLeaf.h`; protected and virtual in the PDB.

**7 constructor rows change only so that their object emits the right functions.** Own name, bytes and calls stay.

- 0x00453E2D is on `engine/CCombatAbilityBlockDefBase.h` now and calls 0x00453DE0 under that row's landed PDB name.
- 0x008FE862, 0x008FE8A6, 0x0090035D, 0x009003A0, 0x009025EE: `#pragma optimize("s", on)`, because the deleting destructors of these state classes have the size-optimised form in Fable.exe (28 bytes; the speed form has 30). 0x008FE8A6, 0x009003A0 and 0x009025EE also declare the base class's destructor, which their deleting destructor calls.
- 0x00981410 sets the two header switches of `CEventVillagerInteraction` and `CEventBase`.

**Helper functions `DestroyOne`** (0x00453E2D, 0x008FE862, 0x0090035D, 0x00710900) stand in an anonymous namespace. VC7.1 writes an implicit destructor as a function of its own only when something calls it, so the helper has one explicit call. It is scaffolding, not retail, is never called, and says so in its comment.

**Three shared headers get switches, off by default.** With the switch off, every including row compiles the text it had.

| Header | Switch | What it does | Used by |
|---|---|---|---|
| `engine/CCombatAbilityBlockDefBase.h` | `FABLE_RETAIL_CCOMBATABILITYBLOCKDEFBASE_CTOR` | declares the constructor and leaves the destructor to the compiler | 0x00453E2D |
| `engine/NEntityEvents_CEventHitBase.h` | `FABLE_RETAIL_NENTITYEVENTS_CEVENTBASE_INLINE_DTOR` | gives `~CEventBase` its empty body, which 0x00811BE0 and 0x009825C0 have expanded (class table 0x0124F2C4) | 0x00811BE0, 0x00981410 |
| `engine/NEntityEvents_CEventVillagerInteraction.h` | `FABLE_RETAIL_CEVENTVILLAGERINTERACTION_IMPLICIT_DTOR` | leaves the destructor to the compiler | 0x00981410 |

**Effect, measured on the objects before and after** (every section except debug data): EFFECT

**Records.** `LABELS.tsv` and `MANIFEST_RELABEL.tsv`: the names of 0x0070CAD0 and 0x0070CC70. `RENAME.tsv`, `SELF_SYMBOLS.tsv` and the binding lines of the callers: the new names. DESCR

**Comments.** All 30 renamed rows have a `// Leaf:` comment with the new name; the 22 thin rows also have a `// Name:` line with the PDB.

## 2. Evidence

- **Deleting destructors**: each address is slot 0 of the class table in the table above, slot 3 for 0x00A87120 (`rebuild/manifest/rtti-vtables-full.tsv`, with the class's RTTI name).
- **Destructors**: each is the function that its class's deleting destructor calls first.
- **0x009825C0**: `ghidra_out/fablewin_pdb_names.tsv` line 86310 has the name. The class table 0x012995A8 has the RTTI name `CEventVillagerInteraction`, its slot 0 is 0x009825A0, and that function has the only call, at 0x009825A3.
- **Bytes and calls**: every function of the kit equals Fable.exe at its address, call targets included.
- Checks before the gate, with the kit applied at PREBASE: STEPS
- Class tables, gate step 6: STEP6. Behaviour tests, `logs/kit_tests.log`: TESTLINE.

## 3. Counts by list entry

- The kit closes 25 lines of the list of names without a landed function: calls of 9 destructors (0x00453E51, 0x004D97CE, 0x00710900, 0x0071EE70, 0x00811BE0, 0x008FDDAA, 0x008FE880, 0x009825C0, 0x00A87140) in copies in the objects of 23 rows: 0x00453E6A, 0x00453E84, 0x00453E9E, 0x00453EB8, 0x004D975C, 0x0070D940, 0x0070FE30, 0x00727580, 0x00811830, 0x00901DC5, 0x00902620, 0x00902DDD, 0x0097E140, 0x0097E270, 0x0097E2D0, 0x0097E380, 0x0097E890, 0x0097EC00, 0x009804A0, 0x00981410, 0x00A85FF0, 0x00A86B10, 0x00A870F0.

## 4. Not checked, and left out

- Two pairs of the same list are not here: 0x00BCBEA0 with 0x00BCBE80 is in C_TREEFILER_1; 0x00820E20 with 0x008278B0 (`CMap`) comes later. The lines of 0x00BCA770 and 0x00827880 stay open until then.
- 0x004549CE: A's rule for its list was "no edit found, so it may be taken"; no other kit edits it.
- The order of functions in a linked image was not looked at.

## Landing
- Queue subject: `land: 17 deleting destructors and the destructors they call take their PDB names (C_NONAME_3)`
- Body: `Seventeen deleting destructors and the destructors that they call were landed by hand under made-up names, some of another class. The class tables name the real ones. 22 rows include their constructor now, six more rows take the PDB name and the shared header, eight rows emit the right functions, and two CAnimSet functions that call a renamed constructor take the shared headers and their own PDB names. The homes 0x00453E51 0x004D97CE 0x00710900 0x008FDDAA 0x008FE880 0x009825C0 go from strong to pick-any, because the original compiler wrote them. No function changes a byte.`
""")
print(len(P),P)
