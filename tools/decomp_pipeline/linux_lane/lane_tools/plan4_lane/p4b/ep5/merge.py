import hashlib, os, re
S=os.environ['S']; E=S+'/p4b/ep5/edits'; sha=lambda b: hashlib.sha1(b).hexdigest()
files=[os.path.relpath(os.path.join(r,f),E) for r,_,fs in os.walk(E) for f in fs]
own={'007bf000':'?GetCreatureFirePosAndOrientation@NThingShot@@YIXABVCThing@@AAVC3DVector@@AAVCRightHandedSet@@@Z','00753ba0':'?ImplementHeadSettings@CTCLook@@AAEXXZ',
     '00a39010':'?LoadFromFile@CCRCSymbolMap@@QAE_NABVCWideString@@ABVCCharString@@@Z','00a38670':'?ParseEnum@CCRCSymbolMap@@IAE_NAAVCStringParser@@ABVCCharString@@@Z'}
ren=[('?SHOT_CREATION_DUMMY@@3VCCharString@@A','?SHOT_CREATION_DUMMY@@3VCCharString@@B','007bf000'),('?SHOT_CREATION_POINT@@3VCCharString@@A','?SHOT_CREATION_POINT@@3VCCharString@@B','007bf000'),
     ('?g_CCharString_013bace4@@3VCCharString@@A','?ST_HEAD_TURN_H@@3VCCharString@@B','00753ba0'),('?g_CCharString_013bace8@@3VCCharString@@A','?ST_HEAD_TURN_V@@3VCCharString@@B','00753ba0'),
     ('?CurrentFilename@CCRCSymbolMap@@2VCWideString@@A','?CurrentFilename@CCRCSymbolMap@@1VCWideString@@A','00a39010'),('?CurrentFilename@CCRCSymbolMap@@2VCWideString@@A','?CurrentFilename@CCRCSymbolMap@@1VCWideString@@A','00a38670')]
tdel=[('?SHOT_CREATION_DUMMY@@3VCCharString@@A','013bacb4','007bf000'),('?SHOT_CREATION_POINT@@3VCCharString@@A','013bacb8','007bf000'),('?g_CCharString_013bace4@@3VCCharString@@A','013bace4','00753ba0'),
      ('?g_CCharString_013bace8@@3VCCharString@@A','013bace8','00753ba0'),('?CurrentFilename@CCRCSymbolMap@@2VCWideString@@A','013d27e8','00a39010')]
for K in ('P4B_EP5','P4B_EP5a'):
    KD=f'{S}/p4b/kits/{K}'; ADV=f'rebuild/candidates/manual/pending/2026-12-15_plan3/{K}'
    with open(KD+'/FILES.tsv','a') as fl:
        for p in sorted(files):
            b=open(E+'/'+p,'rb').read(); d=f'{KD}/stage/{p}'; os.makedirs(os.path.dirname(d),exist_ok=True); open(d,'wb').write(b)
            fl.write('\t'.join([p,sha(b),str(b.count(b'\n')),f'{ADV}/stage/{p}','replace',sha(open(p,'rb').read())])+'\n')
    with open(KD+'/OWNERS.tsv','a') as o:
        for a,l in own.items(): o.write(f'{a}\t{l}\n')
    with open(KD+'/RENAME.tsv','w') as o:
        o.write('old\tnew\taddress\tnote\n')
        for x,y,a in ren: o.write(f"{x}\t{y}\t{a}\t{K}: binder respell onto the definition row's spelling\n")
    with open(KD+'/TABLE_CHANGES.tsv','a') as o:
        for x,t,w in tdel: o.write(f"delete\t{x}\t{t}\t{w}\t{K}: the only binder 0x{w.upper()} was respelt onto the definition row's PDB spelling\n")
    open(KD+'/HDR_AS_HEAD.txt','w').write('00753ba0\n00a39010\n00a38670\n01219f00\n01224100\n012242f0\n')
print('merged', len(files), 'files')
# the datum witness row_sha1 of a thin row whose initializer file the kit also edits: thin file + the EDITED initializer (naming_status.row_sha1)
fix = {'01229920': 'rebuild/src/compiled/01/21/staticinit_STHEADTURNH_0121eba0.cpp', '01229930': 'rebuild/src/compiled/01/21/staticinit_STHEADTURNV_0121ebc0.cpp'}
for K in ('P4B_EP5','P4B_EP5a'):
    KD=f'{S}/p4b/kits/{K}'
    pairs = {l.split('\t')[2]: l for l in open(KD+'/logs/pairs.tsv').read().splitlines()[1:]}
    srcs = {l.split('\t')[0]: l.split('\t')[0] for l in open(KD+'/FILES.tsv').read().splitlines()[1:]}
    old2new = {}
    for thk, ini in fix.items():
        tp = [p for p in srcs if p.startswith('rebuild/src/compiled/') and p.endswith(thk + '.cpp')][0]
        h = hashlib.sha1(open(f'{KD}/stage/{tp}','rb').read() + open(f'{E}/{ini}','rb').read()).hexdigest()
        for fn in ('DATUM_WITNESSES.tsv', 'stage/rebuild/oracles/datum_witnesses.tsv'):
            p = f'{KD}/{fn}'
            if not os.path.exists(p): continue
            ls = open(p).read().split('\n')
            for i, l in enumerate(ls):
                q = l.split('\t')
                if len(q) > 3 and q[0] == thk: old2new[q[3]] = h; q[3] = h; ls[i] = '\t'.join(q)
            open(p, 'w').write('\n'.join(ls))
    # the staged oracle's FILES.tsv sha1 changes with it
    fl = open(KD+'/FILES.tsv').read().split('\n')
    for i, l in enumerate(fl):
        q = l.split('\t')
        if q[0] == 'rebuild/oracles/datum_witnesses.tsv':
            b = open(f'{KD}/stage/{q[0]}','rb').read(); q[1] = sha(b); q[2] = str(b.count(b'\n')); fl[i] = '\t'.join(q)
    open(KD+'/FILES.tsv','w').write('\n'.join(fl))
print('witness hashes refreshed')
