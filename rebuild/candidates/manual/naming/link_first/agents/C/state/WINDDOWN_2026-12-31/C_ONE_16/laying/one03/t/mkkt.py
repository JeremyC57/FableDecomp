"""mkkt.py KIT HANDFILE...: k/KIT/{KIT,HAND}.tsv and kitfiles/VT_GONE.tsv from hand.sh's lines"""
import os,sys
L=os.environ['L']; N=sys.argv[1]; K=L+'/k/'+N; os.makedirs(K+'/kitfiles',exist_ok=True); H=[]; S=[]; B={}; G=[]
for f in sys.argv[2:]:
    for l in open(f):
        if l.startswith('#'): print('OPEN',l.strip()[:150]); continue
        q=l.rstrip('\n').split('\t')
        if len(q)!=4: continue
        H.append(q)
        if q[0]==q[3]: S.append(q)
        else: B.setdefault((q[3],q[2]),[]).append(q[0])
        if q[1].startswith('??_7') and q[0]!=q[3]: G.append(q)
own={q[0] for q in S}; EM={}
for l in open(os.environ['W']+'/rebuild/oracles/reloc_bindings.tsv'):
    q=l.rstrip('\n').split('\t')
    if q[0].startswith('??_7'): EM[(q[0],q[1])]=q[2]
open(K+'/HAND.tsv','w').write('owner\told\tnew\ttarget\n'+''.join('\t'.join(q)+'\n' for q in H))
open(K+'/KIT.tsv','w').write('address\tfamily\tkind\tside\troute\ttarget_spelling\towner_rows\tflags\n'+''.join('%s\t%s\tself\tself\thand_port\t%s\t%s\t\n'%(q[0],N,q[2],q[0]) for q in S)+''.join('%s\t%s\tbinder\tbinder\thand_port\t%s\t%s\t\n'%(t,N,s,','.join(sorted(set(o)))) for (t,s),o in sorted(B.items())))
if G: open(K+'/kitfiles/VT_GONE.tsv','w').write('address\thead_table\temitter\temitter_table\n'+''.join('%s\t%s\t%s\t%s\n'%(q[0],q[1],q[0],q[2]) for q in G))
print(len(S),'self',sum(len(v) for v in B.values()),'callee/table lines',len(G),'tables gone'); [print('no emitter bound',q) for q in G if (q[2],q[3]) not in EM]
