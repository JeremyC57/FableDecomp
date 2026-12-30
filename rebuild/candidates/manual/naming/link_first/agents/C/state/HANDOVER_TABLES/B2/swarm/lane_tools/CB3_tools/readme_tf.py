# readme_tf.py: README of C_TABFN_1 (table from in/ and fn1.tsv; numbers from the logs)
import os,re,sys
L,KITS,W=(os.environ[k] for k in('L','KITS','W')); K='C_TABFN_1'; I=f'{L}/in/{K}/'; D=f'{KITS}/{K}/'; X=lambda a:'0x'+a.upper()
fn={l.split('\t')[0]:l.rstrip('\n').split('\t') for l in open(L+'/uc/fn1.tsv')}
WHY={'004dce6f':'no header has CTCSoundAtmosphere, so the class stands in the row for now (the row had a class of its own before, under the name of the derived class)','0084c4e0':'the header declares the copy constructor, so Clone would call it; retail expands the implicit one'}
HD={'0053d170':'NUISystem_CMenuEntry.h','0053d150':'NUISystem_CMenuEntry.h','00540e10':'NUISystem_CDynamicList.h','0054e4f0':'NUISystem_CFrontEndScreen.h','00543a90':'NUISystem_CIconText.h','0054ff70':'NUISystem_CText.h','0054ff80':'NUISystem_CText.h','006e2cb0':'CTCTalk.h','0077c480':'NGraphicAppearance_CTCGraphicAppearanceSprite.h','007b6a80':'CTCCrateStack.h','0077b2d0':'NGraphicAppearance_CTCGraphicAppearanceAnimatedMesh.h','004e48c3':'CTCContainer.h','00578797':'CTCInventoryExperience.h','006a0ef0':'CCreatureAction_UnsheatheItemFromInventoryWithHasteAction.h'}
A,B=[],[]
for r in open(I+'rows.txt').read().split():
    if r=='007bdcfc': continue
    t=open(I+f'src/{r}.cpp').read(); f=fn[r]; pdb='Ego_r, FableWin' if 'egor' in f[3] else 'FableWin'; own=r in WHY or r in HD
    o=f'| {X(r)} | `{f[1]}` | `{f[2]}` | {pdb} |'
    if own: B.append(o+' '+(WHY.get(r) or f'`{HD[r]}` does not declare this function')+' |')
    else:
        h=[x for x in re.findall(r'#include "engine/([^"]+)"',t) if {'CDraggable':'CScrollBar'}.get(re.search(r'@(\w+)@',f[2])[1],re.search(r'@(\w+)@',f[2])[1]) in x]; assert h,r; A.append(o+f' `{h[0]}` |')
nd=len(open(I+'DESCRIPTIVE.tsv').read().splitlines())-1; tests=open(L+'/nv/tf_tests.txt').read().strip(); leaf=open(L+'/nv/tf_leaf.txt').read().strip()
later=[l.rstrip('\n').split('\t') for l in open(L+'/uc/fn_later.txt') if l.strip()]
g=lambda p:open(p).read() if os.path.exists(p) else ''
base=re.search(r'base (\w{10})',g(f'{L}/{K}.chain.log')); two=sum('Ego_r' in x.split('|')[4] for x in A+B)
old=g(D+'README.md'); m=re.search(r'\n## Copies that differ.*?(?=\n## Landing)',old,re.S); part=(m[0].rstrip()+'\n') if m else ''
hd=lambda c:f'| Row | Name at HEAD | Name now | PDB | {c} |\n|---|---|---|---|---|\n'
t=f'''# C_TABFN_1: 30 functions of class tables get their PDB names, and one caller

Account C kit (builder CB3), from account A's list `name_risk/research/editors/ROWS_TABLES_B.tsv` (ED3), and A's drafts in `name_risk/research/RS2`. 31 rows. No shared header and no compiler flag changes.
Built with `respell_batch.py prep / build` (`--model`, `--hand`) at {base[1] if base else 'BASESHA'}, gated at GATEDSHA.

## 1. What changes, and why

**Problem.** Each of these functions is landed and stands in a slot of a class table of Fable.exe, but under a name that no PDB has: a class named after an address, a placeholder such as `vfunc_92`, a method that is not virtual, a wrong parameter, or
the name of a derived class. The class tables that other rows emit already use the PDB names (or will, once their kits land). A link then finds no function for the slot.

**Change.** Each function takes the name that the PDBs give to the slot. Bytes and called functions stay.

**Rows on the class's shared header ({len(A)})**

{hd('Header')}{chr(10).join(A)}

**Rows that keep a class in the row ({len(B)})**

These cannot take their header, for the reason in the last column. Their class is the one of A's draft: the base class from its header and the virtual functions with the names of the PDB record. No header is changed here; the table kits that follow add the declarations behind switches.

{hd('Why not the header')}{chr(10).join(B)}

In 0x007B6A80 the row had a component base `CTCBase` of its own; it takes `engine/CTCBase.h` now (switch `FABLE_RETAIL_CTCBASE_COMPONENT` for `PeekComponent`, 0x00686D60). The function keeps its 137 bytes.

**The caller, 0x007BDCFC.** `CTCShotDefinitionMultiArrow::GetShotDamage` calls 0x007BEE10 under the old name `?GetShotDamage@CTCShotDefinitionBase@@QBEMXZ`; it now calls the new one. Its own name lacked the namespace and the word virtual:
`?GetShotDamage@CTCShotDefinitionMultiArrow@@QBEMXZ` becomes `?GetShotDamage@CTCShotDefinitionMultiArrow@NThingShot@@UBEMXZ` (Ego_r.pdb and FableWin.pdb). The `#pragma optimize("", on)` at its end sets nothing new for the row's own function; it gives the
copy of the map's `LowerBound`, an inline template that VC7.1 compiles at the end of the file, the project's setting, and with it the form of 0x004365B0. Before, that copy differed.

**Other callers.** 0x00549440 and 0x008EF190 use the new names already. 0x008F1720 calls 0x005E9AA0 as `?EndRound@CTCTavernGame@@QAEXXZ` (not virtual); account A holds that row, and the coordinator passed it on. It stays open here.

**0x0054E4F0** sets `FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA` and ends with `#pragma optimize("s", on)`. The argument type is now the project's `CCountedPointer` itself, so the object holds copies of its `ReleaseData` and `ShareData`; with the switch and the setting they equal
Fable.exe at 0x00429160 and 0x0053CEAE.

**Records.** `CATALOG_EDITS.tsv`: the class of the rows whose class changes. `ORACLE_EDITS.tsv`: the candidate list's name, where it was a stand-in. `DESCRIPTIVE.tsv`: the lines of the {nd} names that are gone. `NOHOME_BOOK.tsv`: the address of two deleting destructors that the compiler now puts into the objects of 0x006A0EF0 and 0x0084C4E0, because their class tables have the right functions: slot 0 of the tables 0x0125CDDC and 0x012740F4, that is 0x006A08D0 and 0x0084AC70. Both copies equal Fable.exe. The landed rows there still have made-up names.

{tests}

{leaf}

## 2. Evidence

- **Slots**: read from Fable.exe by account A (`RS2/SLOTS.tsv`), and checked again here (`logs/slotrtti.py`): all 31 addresses stand in the class table slot that `rebuild/manifest/rtti-vtables.tsv` gives for them.
- **Names**: {two} of the 30 stand in Ego_r.pdb and FableWin.pdb. For the other {30-two}, FableWin.pdb has the symbol; Ego_r.pdb has class and function too, but its body is folded with an equal one and the symbol there is that one's. `pdb_sig_check.py` on `HAND.tsv`: 0 names with another PDB signature.
- **Gate steps run before the gate**, with the kit applied at PREBASE: STEPS
- **Class tables**: gate step 6: STEP6
- **Behaviour tests**: `logs/kit_tests.log`: TESTLINE.

## 3. Counts by list entry

- `ROWS_TABLES_B.tsv`: **30** of the 57 rows of kind "function". It has 1,132 rows.
- Not in any list: 0x007BDCFC.

## 4. Not checked, and left out

- **Five more functions of the list keep their old name for now.** The build refuses a row that keeps a class of its own while `engine/` has a header of that name, and those headers do not declare the function. They come with the table kit of their header: 0x004E48C3 `CTCContainer::GetInterfaceType` (`CTCContainer.h`), 0x00543A90 `NUISystem::CIconText::MakeUnavailableDynamically` (`NUISystem_CIconText.h`), 0x0054FF70 and 0x0054FF80 `NUISystem::CText::MakeUnavailable` and `MakeUnavailableDynamically` (`NUISystem_CText.h`), 0x00578797 `CTCInventoryExperience::OnSerialise` (`CTCInventoryExperience.h`).
- **22 rows of the same kind need a large header with new declarations and come with that header's kit:**

| Row | Name to come | Headers |
|---|---|---|
{chr(10).join(f'| {X(a)} | `{c}` | {b.replace(",",", ")} |' for a,b,c in later)}

- 0x008F1720, the caller held by account A (above).
- The order of functions in a linked image was not looked at.
{part}
## Landing
- Queue subject: `land: 30 functions of class tables get their PDB names (C_TABFN_1)`
- Body: `These functions stand in class tables of Fable.exe but were landed under names that no PDB has, so no table could find them. They take the names of Ego_r.pdb and FableWin.pdb; 19 of them now use their class's shared header. One caller, NThingShot::CTCShotDefinitionMultiArrow::GetShotDamage, gets its own PDB name too. No function changes a byte.`
'''
out=sys.argv[1] if len(sys.argv)>1 else D+'README.md'; open(out,'w').write(t); print(len(A),len(B),two)
