"""sim_einit.py MODE : in wt_ed2 with 12B's texts applied, writes the oracle tables as the kit would leave them; MODE plain = the builder's tables; p = with P lines. For a trial run of naming_status only; restore.sh afterwards."""
import sys,os,csv,re
S=os.environ['S']; os.chdir(S+'/wt_ed2'); mode=sys.argv[1]; K=S+'/codex_review/kits/C_ONE_12B/'
sys.path.insert(0,'tools/decomp_pipeline'); import naming_status as NS
ent=NS.landed_rows(); pr=NS.init_procs()
A='0121ab3f 0121ab5a 0121ab77 0121abb1 0121abce 0121abeb 0121e0c0 0121e0e0 0121e100 0121e120 0121ed00 0121ed20 0121f4b0 0121f4d0'.split()
T=[l.rstrip('\n').split('\t') for l in open(K+'TABLE_CHANGES.tsv')][1:]
LN=[l.rstrip('\n').split('\t') for l in open(K+'_work/LINES.tsv')][1:]
new={(q[0],q[1]):q[3] for q in LN}
p='rebuild/oracles/reloc_bindings.tsv'; L=open(p,encoding='latin1',newline='').read().split('\n'); out=[]; D={(q[1],q[2]) for q in T if q[0]=='delete'}; n=[0,0]
for l in L:
    q=l.split('\t')
    if len(q)>2 and (q[0],q[1]) in D:
        if mode=='p' and q[2] in A and (q[2],q[1]) in new: q[0]=new[(q[2],q[1])]; out.append('\t'.join(q)); n[0]+=1
        else: n[1]+=1
        continue
    if mode=='p' and len(q)>2 and q[2] in A[-2:] and (q[2],q[1]) in new: q[0]=new[(q[2],q[1])]; l='\t'.join(q); n[0]+=1
    out.append(l)
open(p,'w',encoding='latin1',newline='').write('\n'.join(out)); print('table: respelt',n[0],'deleted',n[1])
X=[l.rstrip('\n').split('\t') for l in open(S+'/lanes/ED2/kit_C_ONE_12B/extra/DESCRIPTIVE.tsv')][1:]
if mode=='p': X=[q for q in X if '?A0x' not in q[2]]
p='rebuild/oracles/descriptive_names.tsv'; t=open(p,encoding='latin1',newline='').read(); open(p,'w',encoding='latin1',newline='').write(t+''.join('\t'.join(q[1:])+'\n' for q in X)); print('descriptive lines',len(X))
if mode=='p':
    p='rebuild/oracles/einit_anchors.tsv'; L=open(p).read().split('\n'); out=[]; done=set(); P=[]
    for a in A:
        t=open('rebuild/src/compiled/'+ent[a]['Source'],encoding='latin1').read(); m=re.search(r'extern const (\w+) (\w+)\(',t); x=m[2]
        P.append([a,'P',pr['egor'][x][0][0],x,pr['fablewin'][x][0][0],'?%s@?A0x@@3V%s@@B'%(x,m[1]),NS.row_sha1(ent[a]['Source']),'trial'])
    L=[l for l in L if l.split('\t')[0] not in A and l]+['\t'.join(q) for q in P]; open(p,'w').write('\n'.join(L)+'\n')
    p='rebuild/oracles/einit_thunks.tsv'; L=open(p).read().split('\n'); c=0
    for i,l in enumerate(L):
        q=l.split('\t')
        if q[0] in A: q[2]=NS.row_sha1(ent[q[0]]['Source']); L[i]='\t'.join(q); c+=1
    open(p,'w').write('\n'.join(L)); print('P lines',len(P),'thunk hashes',c)
