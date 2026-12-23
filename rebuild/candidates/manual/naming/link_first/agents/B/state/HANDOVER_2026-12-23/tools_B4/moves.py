"""moves.py KDIR KIT : tracker moves of the kit folder's final tables (kit already assembled by kitfin); w2 must hold the kit's sources; writes MOVES.tsv"""
import json,os,subprocess,sys
K,kit=sys.argv[1:3]; S=os.environ['S']; R=os.environ.get('BT',S+'/p9_b4/w2'); O=S+'/codex_review/kits/'+kit; W=K+'/out/_work'; os.chdir(R)
ps=('rebuild/oracles/reloc_bindings.tsv','rebuild/oracles/self_symbols.tsv','rebuild/oracles/datum_witnesses.tsv','rebuild/oracles/descriptive_names.tsv'); keep={p:open(p,'rb').read() for p in ps}
try:
    open(W+'/tc2.tsv','w').write(open(O+'/TABLE_CHANGES.tsv').read())
    r=subprocess.run(['python3','tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/apply_table.py',W+'/tc2.tsv'],env=dict(os.environ,FABLE_ROOT=R),capture_output=True,text=True); print((r.stdout+r.stderr).strip()[-300:])
    q=[l.split('\t') for l in open(O+'/SELF_SYMBOLS.tsv').read().splitlines()]; d={x[0]:x for x in q if len(x)>3 and len(x[0])==8}
    L=open(ps[1],encoding='utf-8').read().rstrip('\n').split('\n'); seen=set(); o=[]
    for l in L:
        a=l.split('\t')[0]
        if a in d: o.append('\t'.join(d[a])); seen.add(a)
        else: o.append(l)
    print('selves',len(d),'new lines',len(set(d)-seen)); o+=['\t'.join(d[a]) for a in d if a not in seen]
    open(ps[1],'w',encoding='utf-8').write('\n'.join(o)+'\n')
    if os.path.exists(O+'/DATUM_WITNESSES.tsv'):
        t=open(ps[2],encoding='utf-8').read().rstrip('\n'); n=open(O+'/DATUM_WITNESSES.tsv').read().rstrip('\n').split('\n')[1:]; open(ps[2],'w',encoding='utf-8').write(t+'\n'+'\n'.join(n)+'\n'); print('datum witnesses',len(n))
    n=[l.split('\t') for l in open(O+'/DESCRIPTIVE.tsv').read().splitlines()[1:]] if os.path.exists(O+'/DESCRIPTIVE.tsv') else []
    if n:
        D=open(ps[3],encoding='utf-8').read().rstrip('\n').split('\n'); g={x[1] for x in n}; D=[l for l in D if l.split('\t')[0] not in g]+['\t'.join(x[1:5]) for x in n if x[0]!='delete']; open(ps[3],'w',encoding='utf-8').write('\n'.join(D)+'\n'); print('descriptive',len(n))
    subprocess.run(['python3','tools/decomp_pipeline/naming_status.py','--out',W+'/trk2','--dump-rec',W+'/after2.json'],check=True,stdout=subprocess.DEVNULL)
finally:
    for p,b in keep.items(): open(p,'wb').write(b)
b,a=json.load(open(W+'/base.json')),json.load(open(W+'/after2.json')); st=lambda r:(r or {}).get('status','-')
mv=[(x,st(b.get(x)),st(a.get(x))) for x in sorted(set(b)|set(a)) if st(b.get(x))!=st(a.get(x))]
open(K+'/MOVES.tsv','w').write('address\tfrom\tto\n'+''.join('\t'.join(m)+'\n' for m in mv)); print(len(mv),'moves'); print('\n'.join(' '.join(m) for m in mv))
