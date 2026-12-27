"""hostmodel.py KIT: which rows' tests pass without the row's object (host models)"""
import sys,os,re; sys.dont_write_bytecode=True; from pathlib import Path
W=os.environ['FABLE_ROOT']; L=os.environ['L']; K=sys.argv[1]; KD=os.environ['KITS']+'/'+K; sys.path.insert(0,W+'/tools/decomp_pipeline'); import verify_and_land as V
PS=open(W+'/rebuild/build_candidates.ps1',encoding='utf-8-sig').read(); w=Path(L+'/pm/hm_'+K); w.mkdir(exist_ok=True); os.environ['FABLE_HDR_OVERLAY']=KD+'/stage/rebuild/include'; e=V.env()
rows=sorted({m[1] for d,_,f in os.walk(KD+'/stage/rebuild/src') for x in f if (m:=re.search(r'_([0-9a-f]{8})\.cpp$',x))}); h=[]; n=[]
for a in rows:
    b=PS[PS.index("Address = '%s'"%a):]; b=b[:b.index('    }')]; g=lambda n:(re.search(r"\b%s = '([^']*)'"%n,b) or [0,''])[1]; q=KD+'/stage/rebuild/tests/'+g('TestSource'); q=q if os.path.exists(q) else W+'/rebuild/tests/'+g('TestSource')
    (h if V.behaviour_of(open(q,errors='replace').read(),a,g('PassPattern'),w,e)=='PASS' else n).append(a)
print('HOST',len(h),' '.join(h)); print('LINKS',len(n),' '.join(n))
