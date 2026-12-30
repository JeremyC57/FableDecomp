# mkin_ed.py KIT EDDIR...: inputs of a kit from ED1's folders (nv/ed/EDDIR/t = today's text with the patch): whole sources, tests, self lines of HAND.tsv, HOME_CHANGE, LABELS, MANIFEST_RELABEL, CATALOG_EDITS
import os,re,sys,shutil,glob
L=os.environ['L'];os.chdir(os.environ['W']);sys.path[:0]=[os.environ['LT']+'/naming_batch'];import census_pairs as CP
ent=CP.catalog('.');K=sys.argv[1];I=f'{L}/in/{K}';shutil.rmtree(I,ignore_errors=True);os.makedirs(I+'/src')
S={l.split('\t')[0]:l.split('\t')[1] for l in open('rebuild/oracles/self_symbols.tsv')}; leaf=lambda t:(re.findall(r'^// Leaf:\s*(\S+)',t,re.M) or [''])[0]
H=[];R=[];X={f:[] for f in('HOME_CHANGE','LABELS','MANIFEST_RELABEL','CATALOG_EDITS')};HD={}
for d in sys.argv[2:]:
    D=f'{L}/nv/ed/{d}'
    for f in sorted(glob.glob(D+'/t/rebuild/src/compiled/*/*/*.cpp')):
        a=f[-12:-4];R.append(a);shutil.copy(f,f'{I}/src/{a}.cpp');n=leaf(open(f,errors='replace').read());o=S.get(a) or leaf(open('rebuild/src/compiled/'+ent[a]['Source'],errors='replace').read())
        if n and o!=n: H.append((a,o,n,a))
    for f in glob.glob(D+'/t/rebuild/tests/*/*/*.cpp'): os.makedirs(I+'/tests',exist_ok=True); shutil.copy(f,f'{I}/tests/{f[-17:-9]}.cpp')
    for x in X:
        if os.path.exists(f'{D}/{x}.tsv'): t=open(f'{D}/{x}.tsv').read().rstrip('\n').split('\n'); HD[x]=t[0]; X[x]+=[l for l in t[1:] if l]
    for l in open(D+'/HAND.tsv').read().split('\n')[1:]:
        q=l.split('\t')
        if len(q)==4 and q[0]!=q[3]: H.append(tuple(q))
seen=set();out=['owner\told\tnew\ttarget']
for h in sorted(H,key=lambda h:(h[0],h[0]!=h[3])):
    if h not in seen: seen.add(h); out.append('\t'.join(h))
open(I+'/HAND.tsv','w').write('\n'.join(out)+'\n');R=sorted(set(R));open(I+'/rows.txt','w').write('\n'.join(R)+'\n');open(I+'/MODEL.tsv','w').write('row\n'+'\n'.join(R)+'\n')
for x in X:
    if X[x]: open(f'{I}/{x}.tsv','w').write(HD[x]+'\n'+'\n'.join(sorted(set(X[x])))+'\n')
for f in('KIT.tsv','nh.tsv'): shutil.copy(L+'/in/C_STHINGDTOR_3/'+f,I)
print(K,len(R),'rows',len(out)-1,'HAND lines',{x:len(v) for x,v in X.items() if v})
