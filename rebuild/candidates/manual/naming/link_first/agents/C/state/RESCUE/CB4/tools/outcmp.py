"""outcmp.py KIT HOME:ROW[,ROW] ...: the copy of HOME's own function in the HEAD object of outside landed rows against the home object of in/KIT (q/HOME.n.obj): bytes and relocation names"""
import os,sys,glob,subprocess; L,LT,W=(os.environ[k] for k in('L','LT','W')); os.chdir(W); sys.path[:0]=[LT+'/naming_batch',LT+'/coordinator']
import decl_check as DC, census_pairs as CP; ent=CP.catalog('.')
T=L+'/nv/oc'; os.makedirs(T,exist_ok=True)
def secs(p):
    s,y=DC.read(p); return {k[2]:s[i] for k,i in DC._key(s).items() if isinstance(k[2],str) and k[1].startswith('.text')}
import re
nm=lambda h: re.search(r'^// Leaf: (\S+)',open(f'{L}/in/{sys.argv[1]}/src/{h}.cpp').read(),re.M)[1]
for q in sys.argv[2:]:
    h,rs=q.split(':'); n=nm(h); H=secs(f'{L}/q/{h}.n.obj')
    for r in rs.split(','):
        o=f'{T}/{r}.obj'
        if not os.path.exists(o): subprocess.run(['python3','-I',LT+'/c32x/fx/cc.py','rebuild/src/compiled/'+ent[r]['Source'],o]+[f for f in ent[r].get('CompilerFlags','').split() if f not in('/O2','/Oy','/W3')],capture_output=True)
        X=secs(o); a,b=H.get(n),X.get(n)
        if a is None or b is None: print(h,r,'no copy',bool(a),bool(b)); continue
        print(h,r,'keys',[k for k in a if k not in('sel',) and a[k]!=b.get(k)],{k:(len(a[k]),len(b[k])) for k in a if isinstance(a[k],(bytes,list))})
