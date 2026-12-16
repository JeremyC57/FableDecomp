# merge9.py : add the GScratchBuffer respell (initializer datum + binders) to P4B_EP9 (run from the clean worktree root at the build tip)
import hashlib, os
S=os.environ['S']; E=S+'/p4b/ep9/edits'; sha=lambda b: hashlib.sha1(b).hexdigest()
K='P4B_EP9'; KD=f'{S}/p4b/kits/{K}'; ADV=f'rebuild/candidates/manual/pending/2026-12-15_plan3/{K}'
files=sorted(os.path.relpath(os.path.join(r,f),E) for r,_,fs in os.walk(E) for f in fs)
OLD='?CUnprovenGlobal_013CB498@@3VCScratchBuffer@@A'; G='?g_ScratchBuffer@@3VCScratchBuffer@@A'; NEW='?GScratchBuffer@@3VCScratchBuffer@@A'
THK='rebuild/src/compiled/01/22/global_GlobalMethodTailThunk0122a9f0_0122a9f0.cpp'
TST='rebuild/tests/01/22/global_GlobalMethodTailThunk0122a9f0_0122a9f0_test.cpp'
INIT='rebuild/src/compiled/01/22/StaticInitialization_InitializeCUnprovenGlobal013CB498_01224270.cpp'
fl=open(KD+'/FILES.tsv').read().rstrip('\n').split('\n')
for p in files:
    b=open(E+'/'+p,'rb').read(); d=f'{KD}/stage/{p}'; os.makedirs(os.path.dirname(d),exist_ok=True); open(d,'wb').write(b)
    fl.append('\t'.join([p,sha(b),str(b.count(b'\n')),f'{ADV}/stage/{p}','replace',sha(open(p,'rb').read())]))
open(KD+'/FILES.tsv','w').write('\n'.join(fl)+'\n')
# owners: thunks + the changed initializer + every changed binder + every includer of a changed source
own={'01228930':'_$E2','0122a9e0':'_$E2','01224270':'_$E1','009f4a30':'??_GCScratchBuffer@@UAEPAXI@Z'}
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
    for a in sorted(own):
        if a not in ('01228930','0122a9e0','01224270','009f4a30'): o.write(f'{G}\t{NEW}\t{a}\t{K}: binder (or includer of a binder) of 0x013CB498 respelt onto the PDB name\n')
with open(KD+'/TABLE_CHANGES.tsv','a') as o:
    o.write(f'delete\t{OLD}\t013cb498\t01224270\t{K}: the initializer 0x01224270 (and its thin row 0x009F4A30) now defines ?GScratchBuffer@@3VCScratchBuffer@@A\n')
    o.write(f'rewitness\t{NEW}\t013cb498\t01224270\t{K}: the initializer 0x01224270 now defines and binds the PDB spelling (the stand-in thunk 0x0122A9F0, the old witness, keeps the spelling; it becomes a thin row with a DATUM_WITNESSES line in the follow-up pair kit, the GInkeyBuffer pattern 0x01224250 / 0x0122A9E0)\n')
    o.write(f'delete\t{G}\t013cb498\t00416148\t{K}: every binder of 0x013CB498 now spells ?GScratchBuffer@@3VCScratchBuffer@@A\n')
with open(KD+'/ORACLE_EDITS.tsv','a') as o:
    o.write("01224270\tname\t_gapscan::sub_01224270\t`dynamic initializer for 'GScratchBuffer''\n")
open(KD+'/HDR_AS_HEAD.txt','a').write('01224270\n004161a7\n00416148\n009a6610\n009a60d0\n00bde860\n')
fl=open(KD+'/FILES.tsv').read().split('\n')
for i,l in enumerate(fl):
    q=l.split('\t')
    if q[0]=='rebuild/oracles/datum_witnesses.tsv':
        b=open(f'{KD}/stage/{q[0]}','rb').read(); q[1]=sha(b); q[2]=str(b.count(b'\n')); fl[i]='\t'.join(q)
open(KD+'/FILES.tsv','w').write('\n'.join(fl))
print('merged',len(files),'owners',len(own))
# 0x009F4A30 is a landed Option S thin row of 0x01224270 (its source is one #include of the initializer): one object per unit in the links
open(KD+'/OPTION_S.tsv','a').write('009f4a30\t01224270\n')
# the P4B_EP8 leftover: COpinionReactionManager::AttitudeStrings' table witness moves from the binder 0x00683C10 to the initializer 0x0121E480,
# which defines the static (EP8 README "Not closed in this kit"); the same rewitness form as GScratchBuffer's above
with open(KD+'/TABLE_CHANGES.tsv','a') as o:
    o.write(f'rewitness\t?AttitudeStrings@COpinionReactionManager@@0QBVCCharString@@B\t013babd0\t0121e480\t{K}: the P4B_EP8 leftover: the initializer 0x0121E480 defines this private static const array (landed in P4B_EP8) and its _$E1 relocates to it; the witness was the binder 0x00683C10, so the initializer stayed standin\n')
