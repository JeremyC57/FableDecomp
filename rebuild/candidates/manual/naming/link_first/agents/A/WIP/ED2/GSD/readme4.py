"""readme4.py : README of E2_GETDEF_1; numbers are read from the logs"""
import os,re,subprocess
K='E2_GETDEF_1'; E=os.environ; D=E['KITS']+'/'+K; L=E['L']; fin=open(L+'/finish_%s.log'%K).read(); pc=open(D+'/logs/precheck.log').read(); N=len(open(D+'/rows.txt').read().split())
g=lambda r,s=fin:re.search(r,s) or exit('missing '+r)
st=g(r'strict leaf \+ headers: (\d+) / (\d+)'); assert st[1]==st[2]==str(N); ts=g(r'KIT_TESTS \S+ (\d+) rows, 0 not PASS'); ct=g(r'CALLTARGETS \S+ (\d+) references, 0 BAD, 0 BAD VALUE'); hd=g(r'--headers: (\d+) includers of (\d+) headers, (\d+) differ'); g(r'PKGATE \S+ PASS'); g('PRECHECK_PASS'); g('orphans: 0')
sd=open(L+'/ho_%s/STRONGDEF.txt'%K).read(); cl=[x for x in sd.splitlines() if x.startswith('CLASH')]; assert not cl,cl[:3]
c=open(L+'/kit_%s/copies.md'%K).read().rstrip('\n'); m=re.search(r'\| all \| (\d+) \| (\d+) \| (\d+) \| (\d+)',c); assert 'not wrong at HEAD: []' in c
commit=subprocess.run(['git','log','-1','--format=%h'],cwd=E['W'],capture_output=True,text=True).stdout.strip()
n=lambda k:len(re.findall('(?m)^%s\t'%k,sd))
t='''# E2_GETDEF_1: GetSubDef<CAppearanceModifierDef> on the shared template, %d rows with right GetDef and GetSubDef copies

Account A kit (editor ED2). Rows of the research list RS4 (`name_risk/research/RS4`). %d rows, 6 headers with add-only opt-ins; no flag or test changes; 7 functions change their name or a call to it.
Built with `respell_batch.py prep / build --hand --model --headers` at %s, on top of E2_GETSUBDEF_2 and E2_LISTNAMES_1; every check below ran on that commit.

## 1. What changes, and why

**Problem.** `CDefinitionManager::GetDef<T>` and `CDefClassBase::GetSubDef<T>` are member templates: the compiler makes a pick-any copy in every object that uses them. The rows here held copies of `GetSubDef<CAppearanceModifierDef>`, `GetDef<CThingObjectDef>` and `GetDef<CThingBaseDef>` that Fable.exe does not have: stand-in bodies on local classes, strong second definitions, or the right text with the wrong optimize setting.

**Home changes: 0x0057FF92** (`GetSubDef<CAppearanceModifierDef>`; a template, so no line in HOME_CHANGE.tsv is needed). The row stands on the shared headers now and is an instance of the shared body in `engine/CDefClassBase_GetSubDef.h`; a small helper in an unnamed namespace names the instance (confirmed rule 3 form, "address-of scaffolding helper") and is never called. Its bytes are as at HEAD. No landed row defines it strongly any more.

**Edit, the other rows.** They use the shared classes and the opt-ins that give each copy the optimize setting Fable.exe has at its home. Most local stand-in classes of these rows are gone. The own function of every row has the same bytes as at HEAD.
- The seven rows of CTCHeroAttachableAppearanceModifiers (0x00706040 to 0x00706B50) are written on that class's shared header.
- 0x005B43A2 is one row for two editors: account B's finding (`std::find` 0x005BA7F9, element type EClothingSuitPart, from B_FILLN_1) and the def part of this kit. It uses `std::vector<EClothingSuitPart>` and `std::map<EClothingSuitPart, long>` of the shared headers.
- 0x007B7B60 keeps a local class CTCOverheadDisplay: `engine/` has no header of it.
- 0x005B43A2, 0x005B4EBA and 0x005B5BE6 keep STRONG definitions of `GetDef<CThingBaseDef>` and `GetSubDef<CHeroSuitDef>`; the bodies are now the homes' own.

**Open work of 0x0042AF3C** (`GetDef<CThingBaseDef>`): the home stays strong, because 0x005B3D7A (ED1) and 0x00750BE0 (account C) still hold wrong used copies of it. In all rows of this kit the copy is right.

**Headers (add-only opt-ins).** `CDefClassBase_GetSubDef.h`: size bodies of the instances for CAppearanceModifierDef and CVillageDef. `CTCHeroAttachableAppearanceModifiers.h`: declarations of the members these rows define, and the CModifierEntry constructor. `CTCClock.h`, `CTCBed.h`: declaration of OnCreate. `CVillageDef.h`: inline StatGetTypeName. `stlport/fable_action_params_list.h`: size bodies of six `std::list<long>` members. No text changes without the new macros.

## 2. Names

| Address | Old | New | Evidence |
|---|---|---|---|
| 0x005BA7F9 | `_Umove_EWeaponClass` | `std::find<EClothingSuitPart*, EClothingSuitPart>` | its body forwards to `std::__find` 0x005BA30D (landed under that type); its only caller is 0x005B43A2; B_FILLN_1 |
| 0x00708600 | `CRetailVector<CModifierEntry>::erase` | `std::vector<CTCHeroAttachableAppearanceModifiers::CModifierEntry>::erase` | member type in Ego_r.pdb; called by 0x00706370 on that member |
| 0x007066A0 | `(long, long)`, and `(unsigned long, long)` in its caller 0x00706950 | `(long, EHeroAttachableAppearanceModifierType)` | Ego_r.pdb, FableWin.pdb |
| calls in 0x005B43A2, 0x005B5BE6 | made-up names for 0x005BBA94, 0x004292C0 and 0x005BBBF3 | the names those rows already have | their landed rows |

The `find` and `erase` names are instances of STLport templates: the function is read from the bytes, the element type from the caller. The names of the list range inserts, 0x00513B60, 0x005794C3 and 0x00579786, landed before this kit (E2_LISTNAMES_1); 0x00706B50 calls 0x005794C3 by its name now.

## 3. Copies in the %d objects, before and now

Every landed function that stands as a copy in one of the objects, compared with its home (bytes and the names at the call places):

%s

None became wrong. **Step 6b**: %d pairs equal, 0 clash; %d HEAD lines are strong definitions that stood there before.

## 4. Checks

- strict leaf + headers: %d of %d; tests: %s rows, 0 not PASS
- call targets: %s references, 0 bad; orphans: 0
- %s includers of %s headers (the changed ones and the headers that read them) were recompiled by `--headers`; the %s that differ are kit rows
- PKGATE PASS; pre-check PASS

## 5. Not done, not checked

- The full gate and the whole link were not run by the editor.
- 0x0051BF90 and 0x00517590 were claimed for this kit but need no edit: they already bind the right name of 0x00513B60.

## Landing
- Queue subject: `land: GetSubDef<CAppearanceModifierDef> on the shared template, %d rows with right GetDef copies, seven names (E2_GETDEF_1)`
- Body: `Name-risk work, research list RS4. The home 0x0057FF92 is an instance of the shared template GetSubDef now, and no row defines it a second time. %d rows hold right copies of GetSubDef<CAppearanceModifierDef>, GetDef<CThingObjectDef> and GetDef<CThingBaseDef>: wrong copies in their objects go from %s to %s. No own function changes its bytes. Three functions take the names their callers and the PDBs prove: std::find<EClothingSuitPart*>, vector<CModifierEntry>::erase and RemoveAppearanceModifiersCoveringBodyArea. Six headers get add-only opt-ins. Built at %s.`
'''%(N,N,commit,N,c,n('SAME'),n('HEAD'),N,N,ts[1],ct[1],hd[1],hd[2],hd[3],N,N,m[3],m[4],commit)
t=t.replace('7 functions change their name or a call to it','3 functions change their name').replace('right GetDef copies, seven names','right GetDef copies, three names')
open(D+'/README.md','w').write(t); print(m[0])
