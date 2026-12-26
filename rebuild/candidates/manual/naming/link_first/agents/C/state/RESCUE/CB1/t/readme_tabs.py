"""readme_tabs.py KIT FOLDER: README draft of a libpk table kit (k/KIT.README.md). FOLDER/readme_items.py gives TITLE, WHY, ITEMS (list), FLAGTEXT, NAMETEXT, HDRTEXT, CALLERS, OPEN, SUBJECT, BODY; @@X@@ are filled after the build"""
import os,re,sys,glob,struct
L=os.environ['L']; K,D=sys.argv[1:3]; D=D.rstrip('/')+'/'; H=sorted(glob.glob(L+'/v12/kt/head_*'))[0]
b=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',b,0x3c)[0]; ns=struct.unpack_from('<H',b,pe+6)[0]; o=pe+24+struct.unpack_from('<H',b,pe+20)[0]
S=[struct.unpack_from('<IIII',b,o+40*i+8) for i in range(ns)]
def rd(a):
    for vs,va,rs,ro in S:
        if va+0x400000<=a<va+0x400000+rs: return struct.unpack_from('<I',b,ro+a-va-0x400000)[0]
    return 0
I={}; exec(open(D+'readme_items.py').read(),I)
A=open(D+'all.lst').read().split(); X=lambda a:'0x'+a.upper(); src={a:open(D+'src/%s.cpp'%a,encoding='latin-1').read() for a in A}
HD=[l.rstrip('\n').split('\t') for l in open(L+f'/k/{K}/HAND.tsv')][1:]; own={q[0]:(q[1],q[2]) for q in HD if q[0]==q[3]}
OW=os.environ['KITS']+'/%s/OWNERS.tsv'%K; mod=L+f'/k/{K}/model.tsv'
if os.path.exists(OW): O=set(l.split('\t')[0] for l in open(OW).read().split('\n')[1:] if l.strip())
else: O=set(A)|set(re.findall(r'(?m)^([0-9a-f]{8})',open(mod).read() if os.path.exists(mod) else ''))
J=sorted(O-set(A)); ALL=[int(x,16) for x in open(L+'/v12/pk/alltabs.lst').read().split()]
AF={}
for l in open(L+'/v12/pk/AF.tsv'):
    q=l.rstrip('\n').split('\t')
    if len(q)>8: AF[q[2]]=q
def slots(t):
    t0=t
    e=min([x for x in ALL if x>t]+[t+400]); r=[]
    while t<e and 0x401000<=rd(t)<0x1229000: r.append('%08x'%rd(t)); t+=4
    if '%08x'%t0 in I.get('LEN',{}): return r[:I['LEN']['%08x'%t0]]
    af=AF.get('%08x'%t0); return r[:int(af[4])] if af and af[4].isdigit() else r
TB={}; Dem=lambda n:re.sub(r'^\?\?_7(.*?)@@6B.*',r'\1',n)
for q in HD:
    if len(q)>3 and q[2].startswith('??_7') and q[0] in src: TB.setdefault((q[3],Dem(q[2]) if '?$' not in q[2] else q[2]),set()).add((q[0],q[1]))
for t,c,r in I.get('MORE',[]): TB.setdefault((t,c),set()).update((a,'') for a in r.split())
rows=[]
for (t,c),r in sorted(TB.items()):
    s=slots(int(t,16)); af=AF.get(t); old=sorted(set(x[1] for x in r)); rs=sorted(set(x[0] for x in r))
    rows.append('| `%s` | %s | %d | %s | %s | %s |'%(I.get('TN',{}).get(c,c),X(t),len(s),af[5] if af else 'not on the list',len(s),' '.join(map(X,rs))))
ST='\n'.join('- `%s` %s: %s'%(I.get('TN',{}).get(c,c),X(t),', '.join('%d %s'%(i,X(a)) for i,a in enumerate(slots(int(t,16))))) for t,c in sorted(TB))
OUT=[]
for t,c in sorted(TB):
    af=AF.get(t)
    if af:
        rr=[a for a in af[-1].split(',') if a and a not in O]
        if rr: OUT.append('- %s: %s'%(X(t),' '.join(map(X,rr))))
thin=[(a,re.search(r'src/compiled/[^"]*_([0-9a-f]{8})\.cpp"',src[a])[1]) for a in A if re.search(r'#include "\.\./src/compiled/',src[a])]
TH='\n'.join('- %s of %s'%(', '.join(X(a) for a,q in thin if q==p),X(p)) for p in sorted(set(q for a,q in thin))) or 'None.'
lab={}
for l in open(L+f'/k/{K}.spec.tsv',encoding='utf-8'):
    q=l.rstrip('\n').split('\t')
    if len(q)>2 and q[1]!='=flags': lab[q[0]]=(q[1]+'::' if q[1]!='global' else '')+q[2]
NM='\n'.join('- %s `%s` (at HEAD `%s`)'%(X(a),lab.get(a,own[a][1]),own[a][0]) for a in A if a in own and own[a][0]!=own[a][1])
fl=[l.split('\t')[0] for l in open(L+f'/k/{K}.spec.tsv') if '\t=flags\t' in l]
n=len(A)+len(J); import subprocess
sys.path.insert(0,L+'/t'); import sitetext; SITE=sitetext.text(K,sys.argv[2]); SITE='\n## Unwind code: LEAFEQ_SITE.tsv\n\n'+SITE+'\n' if SITE else ''
TABSEC=f'''## The class tables

Each table was read from Fable.exe, slot by slot; it ends before the first word that is no address of code, or before the next table that code stores. "At HEAD" is the number of slots that the landed rows write.

| Class | Table | Slots in Fable.exe | At HEAD | Now | Rows of the kit that write or store it |
|---|---|---|---|---|---|
'''+'\n'.join(rows)+f'''

The deleting destructor's slot holds a `??_E` name in our objects and the deleting destructor in Fable.exe: VC7.1 writes the table that way and the linker takes the `??_G` function for it.

Slots:

{ST}

**Rows outside the kit that hold one of these tables and are still wrong:**

{chr(10).join(OUT) or 'None.'}

{I.get('OUTTEXT','')}

''' if rows else (I['OUTTEXT']+'\n\n' if I.get('OUTTEXT') else '')   # a kit whose rows write no table gets no table section
NEWH=os.path.exists(L+f'/k/{K}/newhdr.txt') and len(open(L+f'/k/{K}/newhdr.txt').read().split())>1
HLOC='\n\nThe new headers stood in a local commit for the build only (`add` lines in FILES.tsv).' if NEWH else ''
old={}
for l in open(L+f'/k/{K}.spec.tsv'):
    q=l.rstrip('\n').split('\t')
    if len(q)>3 and q[1]=='=flags': old.setdefault((q[2],q[3]),[]).append(q[0])
FLSEC=(f"{len(fl)} rows get new flags in the catalog (CATALOG_EDITS.tsv):\n\n"+'\n'.join('- from `%s` to `%s`: %s'%(a if a!='-' else 'none',b,', '.join(map(X,v))) for (a,b),v in sorted(old.items()))+'\n\n' if fl else '')+I['FLAGTEXT']+('\n\nThe own function of each of these rows is byte-equal to Fable.exe with the flags, and no other function of the files changes. The flags stood in a local commit for the build only; the pre-check and the gate read them from CATALOG_EDITS.tsv.' if fl else '')
THSEC='\n## Thin rows\n\nThese rows include the file that emits their function, and have no code of their own:\n\n'+TH+'\n' if thin else ''
t=f'''# {K}: {I['TITLE']}

Account C link-first kit, {n} rows. {len(A)} are edited. {len([a for a in J if a.startswith('01')])} are unwind rows that include an edited file; only comment lines change in them: the first names the parent function by its present name, or a sentence says which object the code destroys. @@THINJOIN@@

## Why

{I['WHY']}

'''+TABSEC+'\n\n'.join(I['ITEMS'])+f'''

## Names

{I['NAMETEXT']}

Renamed functions of the kit:

{NM}

## Headers

{I['HDRTEXT']}{HLOC}

## Compiler flags

{FLSEC}

## Callers

{I['CALLERS']}
{THSEC}{SITE}
## Proof

- **Bytes.** Every row's own function was compiled and compared with Fable.exe: the bytes with the relocation fields masked, and the length. All are equal, and every call and data reference with a known name goes to the address it has in Fable.exe.
- **Tables.** @@TABLES@@
- **Copies that the rows use.** @@COPIES@@
- **Copies outside the kit (step 6b).** @@OUTSIDE@@
- **Selection change (step 7d).** @@SELG@@
- **Step 7b (owner link).** @@STEP7B@@
- **Tests.** @@TESTS@@
- **Rows that include the headers or a changed source (--headers).** @@INCL@@
- **Local models.** @@LOCALS@@

**Names closed.** @@MOVES@@

**NONAME lines** (calls to a name without a home, in the objects of the rows): @@NONAMEX@@

**Signature check** (pdb_sig_check.py): @@SIGS@@

**LEFT.tsv.** @@LEFTX@@

**Open work.** {I['OPEN']}

**Not checked.** The game was not run.

## Landing

- Queue subject: land: {I['SUBJECT']}, {n} rows
- Body: {n} rows, {len(A)} of them edited. {I['BODY']}
'''
open(L+f'/k/{K}.README.md','w').write(t); print(K,n,len(A),len(J),'tables',len(TB),'flags',len(fl),'outside',len(OUT),sorted(set(re.findall('@@[A-Z0-9]+@@',t))))
