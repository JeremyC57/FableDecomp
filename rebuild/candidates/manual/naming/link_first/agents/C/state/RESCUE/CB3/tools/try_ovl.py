# try_ovl.py TREE SRC.cpp ROW [ROWFLAGS_OF]: compiles SRC with TREE's headers: own function against HEAD (bytes, names), differing copies (USED marked), NONAME lines come from usedcopies.py on OUT (nv/ovlo)
import os,sys,re,subprocess
L=os.environ['L'];LT=os.environ['LT']; os.chdir(os.environ['W']); sys.path[:0]=[LT+'/naming_batch',LT+'/coordinator']; import decl_check as DC, census_pairs as CP
ent=CP.catalog('.'); T,src,r=sys.argv[1:4]; O=L+'/nv/ovlo'; os.makedirs(O,exist_ok=True); os.makedirs(O+'/h',exist_ok=True)
def cc(tree,c,o):
    if os.path.exists(o): os.remove(o)
    e=subprocess.run(['timeout','90','python3','-I',LT+'/c32x/fx/cc.py',c,o]+[f for f in (ent[r].get('CompilerFlags') or '').split() if f not in('none','(none)')],capture_output=True,text=True,cwd=tree,env={**os.environ,'FABLE_ROOT':os.path.abspath(tree)}); return e.stdout+e.stderr
h=O+'/h/%s.obj'%r; n=O+'/%s.obj'%r
if not os.path.exists(h): cc('.','rebuild/src/compiled/'+ent[r]['Source'],h)
t=open(src,errors='surrogateescape').read().replace('"../src/','"'+os.path.abspath(T)+'/rebuild/src/'); c=O+'/%s.cpp'%r; open(c,'w',errors='surrogateescape').write(t); e=cc(T,c,n)
if not os.path.exists(n): print(r,'NOCOMPILE',' '.join(re.findall(r'error C\d+:[^\n]{0,160}',e)[:4])); sys.exit(1)
def own(o,me):
    sc,sy=DC.read(o); K=DC._key(sc); i=[K[k] for k in K if k[2]==me]
    if not i: return None
    s=sc[i[0]]; return bytes(next(s[k] for k in ('data','raw','bytes') if k in s)),tuple((of,re.sub(r'^\$.*','$',sy[j]['name']),ty) for of,j,ty in s['rel'])
S={l.split('\t')[0]:l.split('\t')[1] for l in open('rebuild/oracles/self_symbols.tsv')}; lf=lambda f:(re.findall(r'^// Leaf:\s*(\S+)',open(f,errors='replace').read(),re.M) or ['x'])[0]
m=lf(src) if '?' in lf(src) else S.get(r,''); a=own(h,S.get(r) or lf('rebuild/src/compiled/'+ent[r]['Source'])); b=own(n,m) or own(n,S.get(r))
print(r,'NOSELF' if not a or not b else 'SAME' if a==b else 'NAMES '+str([(x[1],y[1]) for x,y in zip(a[1],b[1]) if x!=y][:4]) if a[0]==b[0] else 'OWN DIFFERS %d %d'%(len(a[0]),len(b[0])))
