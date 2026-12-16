# merge8.py : add the EP8 binder / initializer edits to P4B_EP8 and P4B_EP8a (run from the clean worktree root at the build tip)
import hashlib, os
S=os.environ['S']; E=S+'/p4b/ep8/edits'; sha=lambda b: hashlib.sha1(b).hexdigest()
files=sorted(os.path.relpath(os.path.join(r,f),E) for r,_,fs in os.walk(E) for f in fs)
own={'004ca390':'?ConstructFromBinarySave@CThing@@UAEXAAVCMemoryDataInputStream@@ABVCSerialiseInfo@1@@Z',
     '004caa00':'?ConstructFromLevelScript@CThing@@UAE_NPBD@Z'}
G='?g_DefaultSerialisationSectionName@@3VCCharString@@A'; GN='?GlobalSectionName@CLevelLoader@@2VCCharString@@A'
A='?AttitudeStrings@COpinionReactionManager@@2PAVCCharString@@A'; AN='?AttitudeStrings@COpinionReactionManager@@0QBVCCharString@@B'
ren=[(G,GN,'004ca390'),(G,GN,'004caa00'),(A,AN,'0121e480')]
tdel=[(G,'013bab0c','004caa00','both binders (0x004CA390, 0x004CAA00) now read CLevelLoader::GlobalSectionName through engine/CLevelLoader.h (GetGlobalSectionName, as 0x004CA010 of their TU does)'),
      (A,'013babd0','0121e480','the initializer 0x0121E480 now defines the private static const array of engine/COpinionReactionManager.h, the spelling every other binder uses')]
fix={'012295f0':'rebuild/src/compiled/01/21/COpinionReactionManager_EAttitudeStrings_0121e480.cpp'}
for K in ('P4B_EP8','P4B_EP8a'):
    KD=f'{S}/p4b/kits/{K}'; ADV=f'rebuild/candidates/manual/pending/2026-12-15_plan3/{K}'
    fl=open(KD+'/FILES.tsv').read().rstrip('\n').split('\n')
    for p in files:
        b=open(E+'/'+p,'rb').read(); d=f'{KD}/stage/{p}'; os.makedirs(os.path.dirname(d),exist_ok=True); open(d,'wb').write(b)
        fl.append('\t'.join([p,sha(b),str(b.count(b'\n')),f'{ADV}/stage/{p}','replace',sha(open(p,'rb').read())]))
    open(KD+'/FILES.tsv','w').write('\n'.join(fl)+'\n')
    with open(KD+'/OWNERS.tsv','a') as o:
        for a,l in own.items(): o.write(f'{a}\t{l}\n')
    with open(KD+'/RENAME.tsv','w') as o:
        o.write('old\tnew\taddress\tnote\n')
        for x,y,a in ren: o.write(f"{x}\t{y}\t{a}\t{K}: datum respell onto the PDB / shared-header spelling\n")
    with open(KD+'/TABLE_CHANGES.tsv','a') as o:
        for x,t,w,why in tdel: o.write(f"delete\t{x}\t{t}\t{w}\t{K}: {why}\n")
    with open(KD+'/RESIDUAL_OK.tsv','w') as o:
        o.write('symbol\treason\n'); o.write(f"{A}\tthe census matches COpinionReactionManager::AttitudeStrings, which every remaining binder spells as {AN} (the private static const of engine/COpinionReactionManager.h); only the public non-const spelling leaves\n")
    for fn in ('DATUM_WITNESSES.tsv','stage/rebuild/oracles/datum_witnesses.tsv'):
        p=f'{KD}/{fn}'
        if not os.path.exists(p): continue
        ls=open(p).read().split('\n')
        for i,l in enumerate(ls):
            q=l.split('\t')
            if len(q)>3 and q[0] in fix:
                tp=[x.split('\t')[0] for x in fl if x.startswith('rebuild/src/compiled/') and x.split('\t')[0].endswith(q[0]+'.cpp')][0]
                q[3]=sha(open(f'{KD}/stage/{tp}','rb').read()+open(f'{E}/{fix[q[0]]}','rb').read()); ls[i]='\t'.join(q)
        open(p,'w').write('\n'.join(ls))
    fl=open(KD+'/FILES.tsv').read().split('\n')
    for i,l in enumerate(fl):
        q=l.split('\t')
        if q[0]=='rebuild/oracles/datum_witnesses.tsv':
            b=open(f'{KD}/stage/{q[0]}','rb').read(); q[1]=sha(b); q[2]=str(b.count(b'\n')); fl[i]='\t'.join(q)
    open(KD+'/FILES.tsv','w').write('\n'.join(fl))
print('merged',len(files))
