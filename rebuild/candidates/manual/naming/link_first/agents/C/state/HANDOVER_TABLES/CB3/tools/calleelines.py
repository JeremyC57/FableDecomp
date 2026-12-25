# calleelines.py KIT OVL [ROW...]: compiles each row of in/KIT at HEAD and with the kit's text (headers from the tree OVL) and prints the HAND.tsv lines for callees and data of its own function whose name changes: owner old new target
import os,sys,re,struct,subprocess
L=os.environ['L'];LT=os.environ['LT'];os.chdir(os.environ['W']);sys.path[:0]=[LT+'/naming_batch',LT+'/coordinator',L+'/tools'];import decl_check as DC
import importlib.util as U; sp=U.spec_from_file_location('tk',L+'/tools/thinck.py'); tk=U.module_from_spec(sp); sp.loader.exec_module(tk)
K,T=sys.argv[1:3]; I=f'{L}/in/{K}'; R=sys.argv[3:] or open(I+'/rows.txt').read().split(); H=[l.rstrip('\n').split('\t') for l in open(I+'/HAND.tsv')][1:]; have={tuple(h[:3]) for h in H}; me={h[0]:(h[1],h[2]) for h in H if h[0]==h[3]}
S={l.split('\t')[0]:l.split('\t')[1] for l in open('rebuild/oracles/self_symbols.tsv')}
def own(o,m):
    if not os.path.exists(o): return None
    sc,sy=DC.read(o);k=DC._key(sc);i=[k[x] for x in k if x[2]==m]
    if not i: return None
    s=sc[i[0]]; return [(of,sy[j]['name'],ty) for of,j,ty in s['rel']]
for r in R:
    src=f'{I}/src/{r}.cpp'
    p=subprocess.run(['python3',L+'/tools/try_ovl.py',T,src,r],capture_output=True,text=True); lf=(re.findall(r'^// Leaf:\s*(\S+)',open(src,errors='replace').read(),re.M) or [S.get(r)])[0]
    o,n=me.get(r,(S.get(r) or lf,S.get(r) or lf)); a=own(f'{L}/nv/ovlo/h/{r}.obj',o); b=own(f'{L}/nv/ovlo/{r}.obj',n)
    if a is None or b is None or len(a)!=len(b): print('#',r,'head' if a is None else 'new' if b is None else 'other count',o,n,p.stdout.strip()[:200],file=sys.stderr); continue
    for (of,x,ty),(_,y,_) in zip(a,b):
        if x!=y and not x.startswith('$') and not x.startswith('??_C'):
            t=struct.unpack_from('<I',tk.rd(int(r,16)+of,4))[0]; t=(t+int(r,16)+of+4)&0xffffffff if ty==20 else t
            if (r,x,y) not in have: have.add((r,x,y)); print('\t'.join((r,x,y,'%08x'%t)))
