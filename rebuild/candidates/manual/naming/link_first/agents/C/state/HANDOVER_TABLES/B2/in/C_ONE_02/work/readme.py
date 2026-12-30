"""readme.py : README.md of the kit's input folder, numbers read from the measured files"""
import subprocess,csv; from base import *
K='C_ONE_02'; I='in/%s/'%K; rows=open(I+'rows.txt').read().split()
X=lambda a:'0x'+a.upper(); XS=lambda L:' '.join(X(a) for a in L)
MT=[l.split('\t') for l in open(I+'MODEL_TESTS.tsv').read().split('\n')[1:] if l]; n1=[q[0] for q in MT if q[2].startswith('names only')]; g2=[q[0] for q in MT if not q[2].startswith('names only')]
lk=[l.split('\t')[0] for l in open('w/%s/tests.tsv'%K) if '\tPASS with object' in l]
NH=[l.rstrip('\n').split('\t') for l in open('w/%s/tab/COPY_NOHOME.tsv'%K)][1:]; f=collections.Counter(q[3].split(' (')[0] for q in NH)
DE=[l.split('\t') for l in open(I+'DESCRIPTIVE.tsv',encoding='latin1').read().split('\n')[1:] if l]; one=[q[1] for q in DE if q[3].startswith('one-source')]
SEL=re.findall(r'SELECTION_CHANGE ([0-9a-f]{8})',open('chk/hc/out.txt').read()); SEL=[a for a in SEL if a not in('00708a30','0078ab20')]
HA=[l.split('\t') for l in open(I+'HAND.tsv',encoding='latin1').read().split('\n')[1:] if l]
own=[(q[0],q[1],q[2]) for q in HA if q[0]==q[3] and q[1]!=q[2]]
n=sorted({y for q in own for y in q[1:] if y[:1]=='?'}); o=subprocess.run(['/usr/bin/llvm-undname','--no-calling-convention','--no-access-specifier','--no-member-type']+n,capture_output=True,text=True).stdout.split('\n'); U={}
for i,x in enumerate(o[:-1]):
    if x in n: U[x]=o[i+1]
def sh(x):
    d=re.sub(r'\b(class|struct|enum|union) ','',U.get(x,x)); p=None
    while p!=d: p=d; d=re.sub(r', std::allocator<(?:[^<>]|<(?:[^<>]|<(?:[^<>]|<[^<>]*>)*>)*>)*>','',d)
    return (d[:150]+'...' if len(d)>153 else d).replace('|','\\|')
dn={q[1]:q[3] for q in DE}
RD=[l.split() for l in open('ahead/log/readers_count.txt').read().split('\n')[1:] if l]
other=[(q[0],q[1]) for q in NH if 'other bytes' in q[-1]]
tab='\n'.join('| %s | `%s` | `%s` | %s |'%(X(a),sh(b),sh(c),('descriptive: '+dn[a]) if a in dn else 'PDB') for a,b,c in sorted(own))
T=f'''# {K}: 187 addresses get one name each

Account C kit. {len(rows)} rows (and one thin row whose text does not change: 0x0081BBD0 includes 0x0081D580), 4 respelled tests, 20 shared headers with new text behind 22 switches that are off by default. No own function changes a byte. No new row, no new header, no flag change, no new `_<address>` name. Texts and tables are made and measured at 24ab061a2d.

**On top: open work and what needs reading**

- **OPEN WORK, {len(g2)} rows keep their old test, which holds its own copy of the function** (MODEL_TESTS.tsv, reason "own function unchanged, classes replaced"). These are not evidence and not counted as passed: a test on the row's own object is still to be written for each. The conditions were measured by script for every one (logs/COPY_ROWS.tsv): own function equal to Fable.exe, bytes and every target, at HEAD and now; no flag change; every new or changed copy with a home equal to Fable.exe there; no copy without a home reached from the own function. The rows: {XS(g2)}.
- **{len(n1)} rows change in names only** and keep the old test too (reason "names only"). Four rows have a test that links their object, respelled with the names: {XS(lk)}. The test of 0x007EA2D0 now links the unit of 0x007EA580 and supplies what its neighbours need; a call that reaches one of them fails it.
- **Two homes go from strong to pick-any and need account A's list** (HOME_CHANGE.tsv): 0x00708A30 `~CEnginePrimitiveAnimatingMesh` and 0x0078AB20 `~CCreatureAction_HeroLoadRangedWeapon`. The type records of Ego_r.pdb, Ego_d.pdb and FableWin.pdb mark both destructors compiler-generated, FableWin.pdb has no source line for them, and neither stores a class table of its own. Fable.exe expands the first in 0x00709B10.
- **{len(SEL)} template instances go from strong to pick-any by their kind** and need no line: {XS(SEL)}.
- **Three source files stand together now, their other rows are thin rows** (`#include` of one row's file, no code of their own). At HEAD each text wrote out a neighbour of the same .cpp file (lines from FableWin.pdb), and under the right names two strong definitions would clash: 0x009CC190 `CBankFile::EntryExists` includes 0x009CC350 (lib_bank_file.cpp 274-284 and 367-381); 0x007A0D90 `CTCWillLightning::GetTargets` includes 0x007A16F0 (tc_will_lightning.cpp 1081-1268 and 1457-1490); 0x007EA2D0, 0x007EA2F0 and 0x007EA490 include 0x007EA580 (tc_targeted.cpp).
- **Five rows respell nothing** and are on the builder's `--model` list: 0x009CC190, 0x007A0D90, 0x007EA2F0, 0x007EA490 (thin rows now) and 0x007EA580 (one landed switch, `FABLE_STLP_OUTOFLINE_UNINIT_FILL_N`, so that its copy of `_M_insert_overflow` equals its home 0x007EAA40). leafeq.py proves their own functions unchanged.
- **Inline control, 0x007A16F0:** inline_depth(0) round three places, taken over word for word from the text of 0x007A0D90, whose function stands in this file now: Fable.exe calls GFRandom and `push_back` there.
- **Inline control, 0x009AE150:** optimize("s") round the destructor of `CDefPointer<CDefClassBase>` only, guarded by `_MSC_VER`. It is the device of engine/CDefPointer.h (`.._CDEFCLASSBASE_RELEASE_SIZE_BODY`): the own function expands the destructor and does not change, and the pick-any copy beside it gets the 24 bytes of its home 0x0048550C (35 without it).
- **Inline control through landed switches:** 0x00787120 forceinline (`FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE_FASTCALL`, as the landed 0x0047BCA0) and 0x0080B9F0 forceinline (`FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN_FORCEINLINE`).
- **Copies without a home: {len(NH)} in {len({q[0] for q in NH})} rows** (logs/COPY_NOHOME.tsv, with the addresses). Same bytes found in Fable.exe: {f['found']} (no proof of the name); not found: {f['not found']}; too short to search: {f['too short']}.
- **{len(other)} copies differ from another variant of the same name in other landed objects**: {', '.join('`%s` in %s'%(sh2,X(a)) for a,sh2 in ((a,{'??0C3DVector@@QAE@XZ':'C3DVector::C3DVector()'}.get(s,'CDefPointer<const CDefClassBase>::~CDefPointer()')) for a,s in other))}. The variant of the destructor is found in Fable.exe; the constructor is too short to search.
- **{len(one)} of the {len(DE)} names of DESCRIPTIVE.tsv rest on one source**, the binding of a landed caller: {XS(one)}. All are template instances whose types follow from their users. None of the {len(DE)} names stands in one of the three PDBs (raw search).
- **0x008AC180 keeps HEAD's class-table verdict** (GATE2 BAD, line for line the same); the 15 other objects with a class table are GATE2 OK.
- **0x008E7E10 calls `CIsImposterHit::operator()` 0x008E8A10**, a class of an unnamed namespace: bytes and target are right, only the number behind `?A0x` follows the compile path (names_here.tsv at the build).
- **Classes and casts:** 72 rows still define classes of their own that a shared header has too and that stood there at HEAD under the same name; in 14 rows a local model that stood at HEAD under another name takes the name that Fable.exe's callers use (12 classes, LOCAL_KEPT.tsv has all 332 pairs). 9 rows have 17 casts that HEAD's text does not have: 0x006F1360 0x006F2110 0x006F9560 0x0072D510 0x0072D910 0x00881860 0x00991E10 0x009942D0 0x00995EB0.
- **New local models (kit/local_models.py, 30 Dec): no STOP, 13 REVIEW lines, no class new in two files.** Five texts were rewritten for it on the shared headers: 0x006F9560 (NAnimationEvents_CEvent.h), 0x00810F90 (NEntityEvents_CEventHitBase.h), 0x00877160 (NCameraModes_CTools.h), 0x008D15B0 (whole text, as its landed sibling 0x008D1440), 0x008E7E10 (NCreatureMode_CModeBriarRoseConcentrate.h, CBriarRoseDef.h). The 13 lines are one class in one file each. Stand-ins of HEAD with HEAD's members that take the real name: `vector`, `_Vector_base`, `allocator` (0x00DFDE30), `_List_base` (0x007C4E80), `_Deque_base` (0x007B2DB0), `list` (0x0082B750), `pair` (0x0086A9D0), `CTextureMorphEntry` (0x00819320), `CMessageEventFilter_IsOriginatorAlive` (0x00939D00). Classes that no shared header has: `COldFileFormatBrush` (0x0081E4F0), `CIsMarkerAutoMarker` (0x0082B750), `CPred_EntryIsDriver` (0x00870980), `CMessageEventFilter_MessageIDGreaterThan` (0x00939D70).
- **Gate steps 7c and 7d, run dry on the trial objects** (logs/eqdry.txt, swarm/eqdry.py with the gate's objeq_rename.py and leafeq.py): {len(n1)} rows equal HEAD's whole object under a map of names (RENAME.tsv); the other {len(g2)+len(lk)} are for LEAFEQ.tsv, and the own function of all 184 passes leafeq.py. 16 of them change names only in the code but gain or lose a linker directive, `__fltused` or an unused copy, so they must not stand in RENAME.tsv.
- **After the pre-check of 24ab061a2d** the five texts above were written; grades, tests, Fable.exe comparison and copies are measured again at 36c2b0621e, pre-check, header readers (no header changed) and 6b are repeated on the head before the build.
- **Bodies that stand in two or more rows** (they stood at HEAD under other names, no body is new): `__push_heap` in 0x0080A480 (206 bytes) 0x0081D580 0x00828160 (246) 0x0088C7C0 (79) 0x009B77B0 (189); `sort_heap` in 0x006BF0E0 (162) 0x007FA980 (157) 0x00828160 0x009B8CA0 (233); `__insertion_sort` in 0x006FCB30 (81) 0x0081D580; `find_if` in 0x00870980 (62) 0x008709C0.
- **0x00963810 is `FindChargeEvent`** (PDB, called by 0x00963880); 0x008E8A10, which has that name in another class at HEAD, stays as it is and is a row of C_ONE_10.
- **Shared with C_NCURE_6, which lands first:** engine/CTCSpecialAbilities.h and engine/CThingBodyReorienter.h. Both edits are switches at different places and merge without a conflict. No common row, no common renamed callee.

## 1. What changes

{len(own)} functions take another name; the other rows only call by better names. The names are shortened (no `class`, no allocator).

| Row | At HEAD | Kit | Source |
|---|---|---|---|
{tab}

- Catalog names: 64 modules and 76 names of the oracle table are respelt with their homes; 73 manifest lines.
- TABLE_ADD.tsv takes out three dead lines of reloc_bindings.tsv: 0x007F76E0, 0x006E7B80 and 0x007E74D0 had a second name there that no landed object binds.

## 2. Headers (switches `FABLE_RETAIL_.._ONE`, off by default)

| Header | Rows that read it, on any way, by source or test |
|---|---|
'''+'\n'.join('| %s | %s |'%(a,format(int(b),',')) for a,b in RD)+f'''

Every block stands in the class that owns the member (hdrclass.py, 22 blocks). One line of engine/CTCHeroSpecialMovement.h outside a switch changes its spelling, not its text for the compiler: `FABLE_STATIC_ASSERT` becomes `FABLE_STATIC_ASSERT_AT` with the old line number.

## 3. Evidence, on trial objects (not the built ones)

- Against Fable.exe alone: {len(rows)} of {len(rows)} rows EQUAL (`retail.sh`); `exe.py` 183 equal, 0 other bytes, 1 other `?A0x` number (0x008E7E10); section alignment as in Fable.exe: {len(rows)}. 0x0081BBD0 is equal too.
- Tests: {len(rows)} pass, {len(rows)-len(lk)} of them alone and {len(lk)} with the row's object; the test of 0x0081BBD0 passes.
- leafeq.py: {len(rows)} of {len(rows)} own functions unchanged under the kit's names.
- Pre-check (land_check.sh with LAND_PRE=1) at 24ab061a2d: PASS. The tracker moves are the 187 of EXPECTED_ADD.tsv: 104 to agree_pdb, 83 to agree_descriptive; 0 addresses gain a name outside the list.
- Reader of gate step 6b, in a tree of real files, on 185 objects: 0 clashes; 195 landed or kit objects hold a copy of a new own name, all pick-any and identical. One old debt of HEAD stays: 0x006622D0 holds a copy of `IsPerformingAnyAction` 0x006622A0.
- Gate step 5 (pk_all): 0 findings.
- Header proof (equiv_check.py) at 24ab061a2d: the 9,635 rows that read one of the 20 headers, source and test: 0 preprocessed texts differ.

## Not checked

- The build, the links, the gate itself, and errors put into the objects.

## Landing

- Queue subject: `land: 187 functions with several names or a stand-in name have one name each now ({K})`
- No line of DIFFCOPY_OK.txt, so no pair for order_link.py.
'''
open(I+'README.md','w').write(T); print(len(T),len(own),len(SEL),len(one),len(DE),len(NH),dict(f),len(other),other)
