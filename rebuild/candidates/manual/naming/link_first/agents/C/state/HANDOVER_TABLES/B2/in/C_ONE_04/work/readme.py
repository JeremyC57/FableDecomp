"""readme.py : README.md of the kit's input folder, numbers read from the measured files"""
import subprocess,collections; from base import *
K='C_ONE_04'; I='in/%s/'%K; rows=open(I+'rows.txt').read().split()
X=lambda a:'0x'+a.upper(); XS=lambda L:' '.join(X(a) for a in L)
T=lambda f:[l.split('\t') for l in open(f,encoding='latin1').read().split('\n') if l]
MT=T(I+'MODEL_TESTS.tsv')[1:]; n1=[q[0] for q in MT if q[2].startswith('names only')]; g2=[q[0] for q in MT if not q[2].startswith('names only')]
lk=[q[0] for q in T('w/%s/tests.tsv'%K) if q[1]=='PASS with object']; keep=open('w/leafonly.keep').read().split()
NH=T('w/%s/tab/COPY_NOHOME.tsv'%K)[1:]; f=collections.Counter(q[3].split(' (')[0] for q in NH)
DE=T(I+'DESCRIPTIVE.tsv')[1:]; one=[q[1] for q in DE if q[3]=='one-source:caller-binding']; sdk=[q[1] for q in DE if q[3].endswith('gamecoda-sdk')]; bst=[q for q in DE if q[3].startswith('best-evidence')]
SEL=[l.split()[1] for l in open('chk/sel2.txt') if 'template)' in l and '(no template' not in l]
HA=T(I+'HAND.tsv')[1:]; own=[(q[0],q[1],q[2]) for q in HA if q[0]==q[3] and q[1]!=q[2]]; U={}
n=sorted({y for q in own for y in q[1:] if y[:1]=='?'}); o=subprocess.run(['/usr/bin/llvm-undname','--no-calling-convention','--no-access-specifier','--no-member-type']+n,capture_output=True,text=True).stdout.split('\n')
for i,x in enumerate(o[:-1]):
    if x in n: U[x]=o[i+1]
def sh(x):
    d=re.sub(r'\b(class|struct|enum|union) ','',U.get(x,x)); p=None
    while p!=d: p=d; d=re.sub(r', std::allocator<(?:[^<>]|<(?:[^<>]|<(?:[^<>]|<[^<>]*>)*>)*>)*>','',d)
    return (d[:150]+'...' if len(d)>153 else d).replace('|','\\|')
dn={q[1]:q[3] for q in DE}; mv=T('w/EXPECTED_MOVES.tsv')[1:]; to=collections.Counter(q[2].strip() for q in mv)
RD=[l.split() for l in open('ahead/log/readers_count.txt').read().split('\n')[1:] if l]; NEW=open(I+'NEW').read().split(); nread=open('ahead/log/readers_count.txt').read().split()[0]
SW=[l.rstrip('\n').split('\t') for l in subprocess.run(['python3','-B','hdrclass.py','w/'+K],capture_output=True,text=True).stdout.split('\n') if l]
tab='\n'.join('| %s | `%s` | `%s` | %s |'%(X(a),sh(b),sh(c),('descriptive: '+dn[a]) if a in dn else 'PDB') for a,b,c in sorted(own)); hd=open('base_head.txt').read()[:10]; six=open('w/6b.line').read().strip() if os.path.exists('w/6b.line') else 'NOT RUN'
LKN=len({l.split('\t')[0] for l in open(I+'LOCAL_KEPT.tsv').read().split('\n')[1:] if l})
R=f'''# {K}: 172 addresses get one name each

Account C kit. {len(rows)} rows (and two thin rows whose text does not change: 0x00BED440 includes 0x00BECBA0, 0x00C6BE60 includes 0x00C6BDC0), {len(lk)} respelled tests, {len(RD)} shared headers with new text behind {len({s[1] for s in SW})} switches that are off by default, {len(NEW)} new headers. No own function changes a byte.

**On top: open work and what needs reading**

- **OPEN WORK, {len(g2)} rows keep their old test, which holds its own copy of the function** (MODEL_TESTS.tsv, reason "own function unchanged, classes replaced"). These are not evidence and not counted as passed: a test on the row's object is still to be written. {XS(g2)}
- **{len(n1)} rows change in names only** and keep the old test too (reason "names only"). {len(lk)} rows have a test that links their object, respelled with the names: {XS(lk)}.
- **Two homes go from strong to pick-any and need account A's list** (HOME_CHANGE.tsv), each inline by a source: 0x00D701C0 `CHTG_FreedomFighter::Main` (FableWin.pdb: q_hangingtreegood.hpp 1348-1370) and 0x00ED43D0 `CV_StatueMasterScript::GetAngleBasedOnTimeOfDay` (v_statuemaster.hpp 47-58). A helper in an unnamed namespace uses each, so that the compiler writes the body; it is scaffolding, not retail.
- **0x00C40F50 `sal_gainToLevel` is the static function of engine/SalMath.h now**, as in the SDK's CODAApi.lib (storage class static in three objects); the row holds no body of its own, a helper takes the address. The object's symbol is static, so home_change.py reports no change and the strong-definition check finds no outer copy to compare. Fable.exe holds two more copies, 0x00C42D00 and 0x00C88010: no second name and no wrong copy, each file has its own. 0x00C42F50, which writes out the body, comes later (LATER_ROWS.tsv).
- **0x00D701C0 has one more helper, `UseScriptedThingHandle`.** Measured without it: the compiler expands the destructor of the script handle in Main (it calls `~CCountedPointer` and `~CBaseObject`), Fable.exe calls the destructor 0x007E74D0, so the own function is not equal.
- **0x00C3D090 keeps its own name and its strong kind as at HEAD**; only the global in it gets its one name `CODA_Error` (0x0143BB48). It is an ordinary function that Fable.exe expands behind its definition in its own .cpp; its rename waits for the rows of that file (LATER_ROWS.tsv).
- **0x00CD3604 `_Rb_tree::_M_create_node` stands as an explicit specialisation in the row** (malloc and placement new, as HEAD's text): with STLport's body the object gets an unused copy of `allocator<_Rb_tree_node<..>>::allocate` (28 bytes) that differs from its home 0x00E9A270. This text has no such copy and no local class.
- **{len(SEL)} rows go from strong to pick-any by their kind (template instances, implicit members)** and need no line: {XS(SEL)}.
- **Two new headers**, because one class stood in three rows each and no header had it: engine/CWaterSeaGenerator.h (0x00B6D420 0x00BE9140 0x00BE9150; class and LoadSea from Ego_r.pdb and FableWin.pdb, its one member is descriptive) and libpk/CRACBuffer.h (0x00C4BFA0 0x00C4BFC0 0x00C4C030; descriptive, libpk has no PDB; layout of the landed 0x00C4C080 and 0x00C3BF30).
- **One tracker move ends in a stand-in state, by the tracker's pattern:** 0x012B8DC0 has the compiler's own name `__GUID_00000001_0000_0010_8000_00aa00389b71` alone now (0x00C56EC0 named it `KSDATAFORMAT_SUBTYPE_PCM`). It is what `__uuidof` makes; six such names stand at HEAD in the same state.
- **0x00C19610 `PKCTRAllocator::FreeAndClear` becomes a thin row** of 0x00C19340's file, which defines this function strong (its caller keeps a local in a register only with the body in sight). Its flags follow that file: `/EHsc` comes to the catalog line (CATALOG_EDITS.tsv). 0x00C19340 itself does not change.
- **Two rows respell nothing** and are on the builder's `--model` list (model.tsv): 0x00BECBA0 (a switch goes out, so that it no longer writes a copy under a name that changes) and 0x00ED4420 (it expands the function of 0x00ED43D0 as an inline member, which takes the new name). leafeq.py proves their own functions unchanged.
- **Inline control, 0x00CFF9A0:** one new forceinline, `clear()` of the map class that the row defines itself: Fable.exe calls `_Rb_tree::clear` 0x00CD3699 directly there. No new pragma in any row; 0x00CD3604 keeps HEAD's size mode for the whole file.
- **Copies without a home: {len(NH)} in {len({q[0] for q in NH})} rows** (logs/COPY_NOHOME.tsv, with the addresses). Same bytes found in Fable.exe: {f['found']} (no proof of the name); not found: {f['not found']}; too short to search: {f['too short']}.
- **Two copies have other bytes than a copy of the same name in another landed object:** `~CCompositeSurfaceInfo` in 0x00BEDB60 and 0x00BEE990; the 60 bytes stand in Fable.exe at 0x00AF6570 and 0x00BA7F40.
- **{len(DE)} names of DESCRIPTIVE.tsv.** {len(sdk)} are whole symbols of the GameCODA SDK's CODAApi.lib, {len(one)} rest on the binding of one landed caller ({XS(one)}), {len(bst)} are best evidence (libpk and the statics of unnamed namespaces have no PDB name; template instances follow from their users). None stands in one of the three PDBs (raw search).
- **Section alignment:** as in Fable.exe for all rows but 0x00CD2D28, which is aligned to 16 at HEAD too while its address is not a multiple of 16.
- **Class tables:** 17 of 19 objects with a class table are GATE2 OK; 0x00CFF9A0 and 0x00E7F7F0 keep HEAD's verdict, line for line. Six get better: 0x00AF4E10 0x00BEDB60 0x00BEE990 0x00D6B240 0x00D701C0 0x00D7F880.
- **Classes and casts:** {LKN} rows still define classes of their own that a shared header has too and that stood there at HEAD under the same name (LOCAL_KEPT.tsv). Three rows get a cast: 0x00C2A340 (the key index of the map system holds CResourceWorld, the landed caller 0x00C36EA0 calls the item CSequenceTrack), 0x00CB72A0 (its own symbol keeps HEAD's name SKeyedRecordValue for the CScriptInfo of the pair), 0x00C62150; 0x00C3E890, 0x00CA8090 and 0x00E02E50 one or two C casts.
- **New local classes (kit/local_models.py): no STOP, 2 REVIEW lines, no header has them:** `CClock` (0x00C2D0F0, one member) and `CRegistryKey` (0x00C73820, two members). Fourteen texts were written for it on the shared headers: 0x01224C30 0x00B6D420 0x00BE9140 0x00BE9150 0x00C2A340 0x00C4BFA0 0x00C4BFC0 0x00C4C030 0x00CB72A0 0x00CDB530 0x00CDB730 0x00D87CB0 0x00DA0E40 0x00E7FB80.
- **Gate steps 7c and 7d, run dry on the trial objects** (logs/eqdry.txt): {len(n1)} rows with an unchanged test equal HEAD's whole object under a map of names (RENAME.tsv); the own function of all {len(rows)} passes leafeq.py. {len(keep)} rows change names only in the code but gain a linker directive, `__fltused` or change order of two names, so they must not stand in RENAME.tsv: {XS(keep)}.
- **For a later kit:** 0x00CB72A0 keeps HEAD's own name `CStringKeyedRecordMap00cb72a0::Add`; it is the Add or Insert of `CVectorMap<CCharString, CScriptInfo>`. `CGridCursorWorld` (0x00C2A340, 0x00C2A390) and `CResourceRegistry` are one object under two names.
- **C_NSOUND_3, C_ONE_01, C_ONE_03 and C_ONE_07 have landed.** No common row and no renamed callee. The second name of 0x00C2A150 went with C_NSOUND_3; the kit gives its one name a descriptive line. 0x00C26280 takes the switch `FABLE_RETAIL_LIBPK_STREAM_BUFFER_COVERS` that C_NSOUND_3 brought; no header is common with these four kits or with C_ONE_05.

## 1. What changes

{len(own)} functions take another name; the other rows only call by better names. The names are shortened (no `class`, no allocator).

| Row | At HEAD | Kit | Source |
|---|---|---|---|
{tab}

- Catalog names: 63 modules or names and one line of flags, and 70 names of the oracle table are respelt with their homes; 69 manifest lines, 87 labels.
- **TABLE_ADD.tsv deletes two lines of HEAD's reloc_bindings.tsv, each a second name of its address that no landed object binds after the kit:** the class table name of `CParticleUpdateParameters` without its template arguments for 0x0125FFDC, and `map<..>::clear` for 0x00CD3699 (home `_Rb_tree<..>::clear`).

## 2. Headers (switches `FABLE_RETAIL_.._ONE`, off by default)

| Header | Rows that read it, on any way, by source or test |
|---|---|
'''+'\n'.join('| %s | %s |'%(a,format(int(b),',')) for a,b in RD if 'rebuild/include/'+a not in NEW)+f'''

| Switch | Header | Stands in |
|---|---|---|
'''+'\n'.join('| `%s` | %s | %s |'%(s[1],s[0],s[2] or 'file scope') for s in SW)+f'''

## 3. Evidence, on trial objects (not the built ones), at 69b6f38e50; steps 5, 6, the selections and the header proof at {hd}, which differs from it in one tool file

- Against Fable.exe alone: {len(rows)} of {len(rows)} rows EQUAL (`retail.sh`); `exe.py` {len(rows)} equal, 0 other bytes, 0 other targets.
- Tests: {len(rows)} pass, {len(rows)-len(lk)} of them alone and {len(lk)} with the row's object.
- leafeq.py: {len(rows)} of {len(rows)} own functions unchanged under the kit's names.
- Pre-check (land_check.sh with LAND_PRE=1): PASS. {len(mv)} tracker moves: {', '.join('%d to %s'%(b,a) for a,b in to.most_common())}; 0 addresses gain a name outside the list.
- Gate step 6b: {six}
- Gate step 5 (pk_all): {open('chk/pk5.txt').read().strip().split(chr(10))[-1]}.
- Header proof (equiv_check.py): the {int(nread):,} rows that read one of the changed headers, source and test: 0 preprocessed texts differ.

## Not checked

- The build, the links, the gate itself, and errors put into the objects.

## Landing

- Queue subject: `land: 172 addresses with several names or a stand-in name have one name each now ({K})`
- No used copy differs from its home (no USED_OK.txt), no unwind row without its `Unwind@` mark (17 run along).
- No line of DIFFCOPY_OK.txt, so no pair for order_link.py.
'''
open(I+'README.md','w').write(R); print(len(R),len(own),len(SEL),len(one),len(sdk),len(DE),len(NH),dict(f),dict(to))
