import os,sys,re,subprocess,glob
L=os.environ['L'];LT=os.environ['LT']; sys.path[:0]=[LT+'/naming_batch',LT+'/coordinator']; import decl_check as DC, census_pairs as CP
ent=CP.catalog('.'); k=lambda f:{(c[0],c[3],c[6]):c[4][16:24] for c in (l.rstrip('\n').split('\t') for l in open(f)) if len(c)>6 and c[1]=='NONAME'}
a,b=k(L+'/nv/nn/now_v1.txt'),k(L+'/nv/nn/now2.txt'); C={}
for x,ad in a.items():
    if x not in b: C.setdefault(ad,set()).add(x[1][5:])
os.makedirs(L+'/nv/nn/lc',exist_ok=True); bad=0
for ad,n in sorted(C.items()):
    o=f'{L}/nv/nn/lc/{ad}.obj'
    if not os.path.exists(o): subprocess.run(['nice','-n','15','timeout','90','python3','-I',LT+'/c32x/fx/cc.py','rebuild/src/compiled/'+ent[ad]['Source'],o]+[f for f in (ent[ad].get('CompilerFlags') or '').split() if f not in('none','(none)')],capture_output=True)
    sc,sy=DC.read(o); d={q[2] for q in DC._key(sc)}; ok=all(x in d for x in n); bad+=not ok; print(ad,'OK' if ok else 'NOT DEFINED',sorted(n)[0][:90])
print(len(C),'called functions,',bad,'without the name; rows no longer open',len({x[0] for x in a}-{x[0] for x in b}),'lines',len(a)-len(b))
