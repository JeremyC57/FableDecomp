# merge9.py : add the GScratchBuffer respell (initializer datum + binders) to P4B_EP9 (run from the clean worktree root at the build tip)
import hashlib, os
S=os.environ['S']; E=S+'/p4b/ep9/edits'; sha=lambda b: hashlib.sha1(b).hexdigest()
K='P4B_EP9'; KD=f'{S}/p4b/kits/{K}'; ADV=f'rebuild/candidates/manual/pending/2026-12-15_plan3/{K}'
files=sorted(os.path.relpath(os.path.join(r,f),E) for r,_,fs in os.walk(E) for f in fs)
OLD='?CUnprovenGlobal_013CB498@@3VCScratchBuffer@@A'; G='?g_ScratchBuffer@@3VCScratchBuffer@@A'; NEW='?GScratchBuffer@@3VCScratchBuffer@@A'
THK='rebuild/src/compiled/01/22/global_GlobalMethodTailThunk0122a9f0_0122a9f0.cpp'
TST='rebuild/tests/01/22/global_GlobalMethodTailThunk0122a9f0_0122a9f0_test.cpp'
INIT='rebuild/src/compiled/01/22/StaticInitialization_InitializeCUnprovenGlobal013CB498_01224270.cpp'
# the GScratchBuffer thunk: the PDB name (ep_build read the datum's HEAD stand-in spelling)
thk=open(f'{KD}/stage/{THK}').read().split('\n')
thk[0]="// `dynamic atexit destructor for 'GScratchBuffer'' -- destroys the static GScratchBuffer at exit (??1CInitBaseClass@@UAE@XZ)"
thk[3]="// Name: Ego_r.pdb .\\Release\\lib_global_data.obj proc 6 / FableWin.pdb .\\Debug\\lib_global_data.obj proc 10: `dynamic atexit destructor for 'GScratchBuffer'' (two PDBs; the objects agree)."
thk[4]="//   The static: ?GScratchBuffer@@3VCScratchBuffer@@A (0x013CB498), defined by the initializer row's TU (respelt from ?CUnprovenGlobal_013CB498@@3VCScratchBuffer@@A in this kit)."
open(f'{KD}/stage/{THK}','w').write('\n'.join(thk))
t=open(f'{KD}/stage/{TST}').read().replace('dynamic atexit destructor of CUnprovenGlobal_013CB498','dynamic atexit destructor of GScratchBuffer'); open(f'{KD}/stage/{TST}','w').write(t)
fl=open(KD+'/FILES.tsv').read().rstrip('\n').split('\n')
for i,l in enumerate(fl[1:],1):
    q=l.split('\t')
    if q[0] in (THK,TST): b=open(f'{KD}/stage/{q[0]}','rb').read(); q[1]=sha(b); q[2]=str(b.count(b'\n')); fl[i]='\t'.join(q)
for p in files:
    b=open(E+'/'+p,'rb').read(); d=f'{KD}/stage/{p}'; os.makedirs(os.path.dirname(d),exist_ok=True); open(d,'wb').write(b)
    fl.append('\t'.join([p,sha(b),str(b.count(b'\n')),f'{ADV}/stage/{p}','replace',sha(open(p,'rb').read())]))
open(KD+'/FILES.tsv','w').write('\n'.join(fl)+'\n')
# owners: thunks + the changed initializer + every changed binder + every includer of a changed source
own={'01228930':'_$E2','0122a9e0':'_$E2','0122a9f0':'_$E2','01224270':'_$E1','009f4a30':'??_GCScratchBuffer@@UAEPAXI@Z'}
import re, subprocess
def leaf(a):
    for r,_,fs in os.walk('rebuild/src/compiled/'+a[:2]+'/'+a[2:4]):
        for f in fs:
            if f.endswith('_'+a+'.cpp'):
                q=os.path.join(r,f); q=os.path.join(E,q) if os.path.exists(os.path.join(E,q)) else q
                m=re.search(r'^// Leaf:\s*(\S+)',open(q,encoding='utf-8',errors='replace').read(),re.M); return m.group(1) if m else ''
for p in files:
    if p.startswith('rebuild/src/'): a=p[-12:-4]; own.setdefault(a,leaf(a))
for a in ('00a9b640','00a9d2a0','00a9ae60','00a98f40','00a9a730','00a99420'): own.setdefault(a,leaf(a))
open(KD+'/OWNERS.tsv','w').write('address\tleaf\n'+''.join(f'{a}\t{l}\n' for a,l in own.items()))
with open(KD+'/RENAME.tsv','w') as o:
    o.write('old\tnew\taddress\tnote\n')
    o.write(f'{OLD}\t{NEW}\t01224270\t{K}: the initializer defines the static under its two-PDB name\n')
    o.write(f'{OLD}\t{NEW}\t009f4a30\t{K}: thin row of the initializer 0x01224270 (same TU)\n')
    o.write(f'{OLD}\t{NEW}\t0122a9f0\t{K}: thin row of the initializer 0x01224270 (same TU)\n')
    for a in sorted(own):
        if a not in ('01228930','0122a9e0','0122a9f0','01224270','009f4a30'): o.write(f'{G}\t{NEW}\t{a}\t{K}: binder (or includer of a binder) of 0x013CB498 respelt onto the PDB name\n')
with open(KD+'/TABLE_CHANGES.tsv','a') as o:
    o.write(f'delete\t{OLD}\t013cb498\t01224270\t{K}: the initializer 0x01224270 (and its thin rows) now defines ?GScratchBuffer@@3VCScratchBuffer@@A\n')
    o.write(f'rewitness\t{NEW}\t013cb498\t01224270\t{K}: the initializer 0x01224270 now defines and binds the PDB spelling (its thin thunk 0x0122A9F0, the old witness, closes through its DATUM_WITNESSES line; the GInkeyBuffer pattern 0x01224250 / 0x0122A9E0)\n')
    o.write(f'delete\t{G}\t013cb498\t00416148\t{K}: every binder of 0x013CB498 now spells ?GScratchBuffer@@3VCScratchBuffer@@A\n')
with open(KD+'/ORACLE_EDITS.tsv','a') as o:
    o.write("0122a9f0\tname\t`dynamic atexit destructor for 'GScratchBuffer'`\t`dynamic atexit destructor for 'GScratchBuffer''\n")
    o.write("01224270\tname\t_gapscan::sub_01224270\t`dynamic initializer for 'GScratchBuffer''\n")
open(KD+'/HDR_AS_HEAD.txt','a').write('01224270\n004161a7\n00416148\n009a6610\n009a60d0\n00bde860\n')
# datum witness of the GScratchBuffer thunk: the PDB spelling, row_sha1 over the thin file + the edited initializer
for fn in ('DATUM_WITNESSES.tsv','stage/rebuild/oracles/datum_witnesses.tsv'):
    p=f'{KD}/{fn}'
    if not os.path.exists(p): continue
    ls=open(p).read().split('\n')
    for i,l in enumerate(ls):
        q=l.split('\t')
        if len(q)>3 and q[0]=='0122a9f0':
            q[2]=NEW; q[3]=sha(open(f'{KD}/stage/{THK}','rb').read()+open(f'{E}/{INIT}','rb').read()); ls[i]='\t'.join(q)
    open(p,'w').write('\n'.join(ls))
fl=open(KD+'/FILES.tsv').read().split('\n')
for i,l in enumerate(fl):
    q=l.split('\t')
    if q[0]=='rebuild/oracles/datum_witnesses.tsv':
        b=open(f'{KD}/stage/{q[0]}','rb').read(); q[1]=sha(b); q[2]=str(b.count(b'\n')); fl[i]='\t'.join(q)
open(KD+'/FILES.tsv','w').write('\n'.join(fl))
print('merged',len(files),'owners',len(own))
