# handgen.py KIT (a kit with include rows: put its sources into the tree first, HEAD's come from git): HAND.tsv, KIT.tsv and MODEL.tsv of a kit whose sources stand in in/KIT/src: compiles HEAD's and the new source of every row and pairs the names of the own function (self and every relocation at the same place)
import os,sys,glob,subprocess,collections,shutil; L,LT,W=(os.environ[k] for k in('L','LT','W')); os.chdir(W); sys.path[:0]=[LT+'/naming_batch',LT+'/coordinator']
import decl_check as DC
from objeq_rename import N
import census_pairs as CP; ent=CP.catalog('.')
K=sys.argv[1]; I=f'{L}/in/{K}'; T=f'{L}/nv/hg_{K}'; os.makedirs(T,exist_ok=True)
SF={l.split('\t')[0]:l.rstrip('\n').split('\t')[1] for l in open('rebuild/oracles/self_symbols.tsv') if '\t' in l}
B=collections.defaultdict(set)
for l in open('rebuild/oracles/reloc_bindings.tsv'):
    c=l.rstrip('\n').split('\t')
    if len(c)>2: B[c[0]].add(c[1])
for a,s in SF.items(): B[s].add(a)
def cc(s,o):
    if os.path.exists(o) and (o.endswith('.h.obj') or os.path.getmtime(o)>os.path.getmtime(s)): return
    a=os.path.basename(o)[:8]; subprocess.run(['python3','-I',LT+'/c32x/fx/cc.py',s,o]+[f for f in ent[a].get('CompilerFlags','').split() if f not in('/O2','/Oy','/W3')],capture_output=True)
def own(p,leaf):
    s,y=DC.read(p)
    c=[(k,i) for k,i in DC._key(s).items() if isinstance(k[2],str) and k[1].startswith('.text')]
    m=[(k,i) for k,i in c if k[2]==leaf] or [(k,i) for k,i in c if N(k[2])==N(leaf)] or [(k,i) for k,i in c if s[i].get('sel') is None] or [(k,i) for k,i in c if leaf.strip('?_') in k[2]]
    if not m: print('NO OWN',p,leaf,[k[2] for k,i in c]); return None
    k,i=m[0]; return k[2],s[i]['raw'],{o:(N(y[j]['name']),y[j]) for o,j,t in s[i]['rel']},len(m)
H=[];rows=open(I+'/rows.txt').read().split(); leafs={}
import re
NMX=dict(l.split('=',1) for l in open(I+'/names.txt').read().split() if '=' in l) if os.path.exists(I+'/names.txt') else {}
for r in rows:
    h=glob.glob(f'rebuild/src/compiled/*/*/*_{r}.cpp')[0]; n=f'{I}/src/{r}.cpp'; q=f'{T}/{r}.h.cpp'; open(q,'wb').write(subprocess.run(['git','show','HEAD:'+h],capture_output=True).stdout) if not os.path.exists(q) else 0; h=q; C1=[f'{L}/r/{K}/cmp/{r}.{x}.obj' for x in ('head','new')]
    if all(map(os.path.exists,C1)): shutil.copy(C1[0],f'{T}/{r}.h.obj'); shutil.copy(C1[1],f'{T}/{r}.n.obj')   # rk1.py's objects: compiled in the patched tree, right for new headers and thin rows
    else: cc(h,f'{T}/{r}.h.obj'); cc(n,f'{T}/{r}.n.obj')
    lh=SF.get(r) or re.search(r'// *Leaf: *(\S+)',open(h).read())[1]; ln=(re.search(r'// *Leaf: *(\S+)',open(n).read()) or [0,NMX.get(r) or lh])[1]; ln=NMX.get(r,ln); leafs[r]=ln   # the full name of names.txt first: a short leaf can hit a base class
    print(r,end=" ",flush=True); a,b=own(f'{T}/{r}.h.obj',lh),own(f'{T}/{r}.n.obj',ln)
    if not a or not b: continue
    if b[0]!=ln: print(r,'OWN?',b[0],ln)
    if a[1]!=b[1] or sorted(a[2])!=sorted(b[2]): print(r,'own function not the same bytes or places')
    if a[0]!=b[0]: H.append((r,a[0],b[0],r))
    seen=set()
    for o in sorted(set(a[2])&set(b[2])):
        x,y=a[2][o][0],b[2][o][0]
        if x!=y and (x,y) not in seen and x[0]!='$' and y[0]!='$':
            seen.add((x,y)); t=(B[x]&B[y]) or B[y] or B[x]; H.append((r,x,y,' '.join(sorted(t)) or '?'))
open(I+'/HAND.tsv','w').write('owner\told\tnew\ttarget\n'+''.join('\t'.join(h)+'\n' for h in H))
open(I+'/KIT.tsv','w').write('address\tfamily\tkind\tside\troute\ttarget_spelling\towner_rows\tflags\n'+''.join(f'{r}\tNAMES\tself\tself\thand_port\t{n}\t{r}\t\n' for r,o,n,t in H if r==t))
open(I+'/MODEL.tsv','w').write('row\n'+''.join(r+'\n' for r in rows)); print(len(rows),'rows',len(H),'pairs')
