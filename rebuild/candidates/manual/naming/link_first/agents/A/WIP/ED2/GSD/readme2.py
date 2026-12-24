import os,re,subprocess
K='E2_GETSUBDEF_2'; E=os.environ; D=E['KITS']+'/'+K; L=E['L']; fin=open(L+'/finish_%s.log'%K).read(); pc=open(D+'/logs/precheck.log').read()
g=lambda r,s=fin:re.search(r,s) or exit('missing '+r)
st=g(r'strict leaf \+ headers: (\d+) / (\d+)'); assert st[1]==st[2]=='26'; ts=g(r'KIT_TESTS \S+ (\d+) rows, 0 not PASS'); ct=g(r'CALLTARGETS \S+ (\d+) references, 0 BAD, 0 BAD VALUE'); hd=g(r'--headers: (\d+) includers of (\d+) headers, (\d+) differ'); g(r'PKGATE \S+ PASS'); g('PRECHECK_PASS')
sd=open(L+'/ho_%s/STRONGDEF.txt'%K).read(); cl=[x for x in sd.splitlines() if x.startswith('CLASH')]; assert not cl,cl[:3]
c=open(L+'/kit_%s/copies.md'%K).read().rstrip('\n'); m=re.search(r'\| all \| (\d+) \| (\d+) \| (\d+) \| (\d+)',c); assert 'not wrong at HEAD: []' in c
commit=subprocess.run(['git','log','-1','--format=%h'],cwd=E['W'],capture_output=True,text=True).stdout.strip()
def n(k): return len(re.findall('(?m)^%s\t'%k,sd))
t='''# E2_GETSUBDEF_2: 4 GetSubDef homes on the shared template, 22 rows that hold copies of them

Account A kit (editor ED2). Rows of the research list RS4 (`name_risk/research/RS4`). 26 rows, 6 headers with add-only opt-ins; no flag or test changes, 6 names change.
Built with `respell_batch.py prep / build --hand --model --headers` at %s, on top of E2_GETSUBDEF_1; every check below ran on that commit.

## 1. What changes, and why

**Problem.** `CDefClassBase::GetSubDef<T>` is a member template: the compiler makes a pick-any copy in every object that uses it. Four more instances were landed as strong explicit specializations on local stand-in classes, and other landed rows held wrong copies of them. 0x005B1E5A was defined twice: strong in its own row, and as a pick-any copy in the object of 0x005AC10E (reported by account C). With this kit both are pick-any, with the same bytes.

**Edit, homes.** As in E2_GETSUBDEF_1: the row stands on the shared headers and is an instance of the shared body in `engine/CDefClassBase_GetSubDef.h`. A small helper in an unnamed namespace names the instance, so that the object emits it (confirmed rule 3 form, "address-of scaffolding helper"). The helper is never called.

**Home changes: 0x005130A0, 0x0059350C, 0x005BADE1, 0x005B1E5A** (templates, so no line in HOME_CHANGE.tsv is needed)

| Home | Function | Bytes |
|---|---|---|
| 0x005130A0 | `CDefClassBase::GetSubDef<CShopDef>` | as at HEAD |
| 0x0059350C | `CDefClassBase::GetSubDef<CStockItemDef>` | as at HEAD |
| 0x005BADE1 | `CDefClassBase::GetSubDef<CInventoryItemDef>` | as at HEAD |
| 0x005B1E5A | `CDefClassBase::GetSubDef<CHeroTitleDef>` | as at HEAD |

**Edit, the other rows.** They use the shared template and the opt-ins that give each copy the optimize setting Fable.exe has at its home. Most of them drop local stand-in classes for the shared headers. The own function of every row has the same bytes as at HEAD.
- 0x005AF64E: only its GetSubDef part changes, as agreed with account C.
- 0x00646DBD and 0x007744A0 keep a STRONG definition, of `GetDef<CThingObjectDef>` (home 0x0042B040) and of `GetDef<CThingBaseDef>` (home 0x0042AF3C). Its body is now the home's own. Other rows still define these two strongly; the next kit (E2_GETDEF_1) goes on with them.
- 0x005B4EBA no longer defines `IS_THING_ALIVE<const CThing*>` itself. It uses the pick-any copy of `engine/ThingAlive.h` (opt-in `FABLE_RETAIL_IS_THING_ALIVE_CONSTTHING_SPEED_OWNER`, already there): 21 bytes, equal to the home 0x00436380 in Fable.exe, which retail calls at this place (0x005B586E). The first version of this kit kept the strong definition, and the owner link (step 7b) refused it against the pick-any copy in 0x006BFFD0.
- 0x007744A0 keeps its local class CTCShop: its class table names wait for 0x007720C0 (C) and 0x007783D0 (ED1).

**Headers (add-only opt-ins).** `CDefClassBase_GetSubDef.h`: size bodies of the four instances and of CDefPointer<const CInventoryItemDef>::Release. `CHeroTitleDef.h`, `CHeroExperienceDef.h`: member layouts of Ego_r.pdb. `CTCHeroExperience.h`, `CTCBuyableHouse.h`, `CTCStockItem.h`: declarations of one landed member each. No text changes without the new macros.

## 2. Names

| Address | Old | New | Evidence |
|---|---|---|---|
| 0x013B8BC8 | `s_CachedDefIndex` (made up) | `?MostRecentDefIndexCached@CTCInventoryItem@@0JA` | Ego_d; one PDB |
| 0x013B8C14 | `s_CachedThingDef` | `?MostRecentThingDef@CTCInventoryItem@@0V?$CDefPointer@$$CBVCThingBaseDef@@@@A` | Ego_d; one PDB |
| 0x005D91F0 (call in 0x005BF654) | `GetCategoryIdentifier` | `?GetInventoryCategory@CTCInventoryItem@@QBEJXZ` | Ego_r.pdb, FableWin.pdb |
| 0x00773C00 (call in 0x00773E10) | `SetStockState(long)` | `?SetStockState@CTCShop@@QAEXW4ESTOCK_STATE@1@@Z` | Ego_r.pdb, FableWin.pdb |
| 0x009812C0 (call in 0x0094BB20) | `AIAction_SpeakAISpeechToTarget` returning long | the PDB form with EAIActionReturn / EAIActionRepeat | Ego_r.pdb, FableWin.pdb |
| 0x007F4F40 (own name) | `CTCStockItem_Methods::GetSellersBanter` | `?GetSellersBanter@CTCStockItem@@QAEKXZ` | Ego_r.pdb, FableWin.pdb |

`DESCRIPTIVE.tsv` retires the line of 0x013B8BC8. The third static, 0x013B8C18, follows in the kit E2_CACHEDDEF_1.

## 3. Copies in the 26 objects, before and now

Every landed function that stands as a copy in one of the objects, compared with its home (bytes and the names at the call places):

%s

The %s that stay wrong are the same functions as at HEAD; none became wrong.

**Step 6b**: %d pairs equal, 0 clash. %d HEAD lines are strong definitions that stood there before.

## 4. Checks

- strict leaf + headers: 26 of 26; tests: %s rows, 0 not PASS
- call targets: %s references, 0 bad; class tables: the one of 0x007744A0 (`??_7CTCShop@@6B@`) is word for word HEAD\'s, wrong entries included (see section 1); orphans: 0
- %s includers of %s headers (the changed ones and the headers that read them) were recompiled by `--headers`; the %s that differ are kit rows
- owner link (step 7b, run by the editor on the kit's objects with the gate's `lnk.py` and `lnk_gained.py`): no LNK2005 symbol or definer gained
- PKGATE PASS; pre-check PASS

## 5. Not done, not checked

- The full gate and the whole link were not run by the editor.
- The 16 wrong copies of 0x005AF64E and the others in the table stay on the open list.

## Landing
- Queue subject: `land: 4 GetSubDef homes on the shared template and 22 rows with right copies (E2_GETSUBDEF_2)`
- Body: `Name-risk work, research list RS4. Four more instances of the member template CDefClassBase::GetSubDef (CShopDef, CStockItemDef, CInventoryItemDef, CHeroTitleDef) are instances of the shared template now; 0x005B1E5A is no longer defined twice. 22 more rows hold right copies: wrong copies in the 26 objects go from %s to %s. No own function changes its bytes. Two CTCInventoryItem statics take their Ego_d names, three calls and one own name their PDB names. Six headers get add-only opt-ins. Built at %s.`
'''%(commit,c,m[4],n('EQUAL') if n('EQUAL') else len(sd.splitlines())-n('HEAD'),n('HEAD'),ts[1],ct[1],hd[1],hd[2],hd[3],m[3],m[4],commit)
open(D+'/README.md','w').write(t); print(re.search(r'\*\*Step 6b.*',t)[0]); print(sorted({l.split('\t')[0] for l in sd.splitlines()}))
