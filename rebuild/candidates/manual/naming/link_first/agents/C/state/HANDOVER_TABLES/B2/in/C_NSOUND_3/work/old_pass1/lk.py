"""lk.py ROW..: link message of a joined row's test on its new object, with the kit's headers and with HEAD's (x)"""
import sys,os,re,subprocess
from pathlib import Path
B='SCRATCH/lanes/CD2/n3/'; W='SCRATCH/lanes/CD2/tree'; sys.path.insert(0,W+'/tools/decomp_pipeline'); v=sys.argv[1]; os.environ['FABLE_HDR_OVERLAY']=B+v+'/rebuild/include'; import verify_and_land as V
e=V.env(); T=Path(B+'rt/lk'); T.mkdir(parents=True,exist_ok=True); PS=open(W+'/rebuild/build_candidates.ps1',encoding='utf-8-sig').read()
for a in sys.argv[2:]:
    b=PS[PS.index("Address = '%s'"%a):]; b=b[:b.index('    }')]; g=lambda k:(re.search(r"\b%s = '([^']*)'"%k,b) or [0,''])[1]
    f=B+f'jtests/{a}.cpp'; f=f if v=='t' and os.path.exists(f) else W+'/rebuild/tests/'+g('TestSource'); (T/f'{a}.test.cpp').write_text(open(f).read()); o=T/f'{a}.t.obj'; o.unlink(missing_ok=True)
    c=V.cl(['/nologo','/c','/Od','/W3',f'/Fo{o}',str(T/f'{a}.test.cpp')],e); s=B+f'joinobj/{a}.'+('new' if v=='t' else 'head')+'.obj'
    r=V.run_tool(V.VC/'bin'/'link.exe',['/nologo',f'/out:{T/(a+".exe")}',s,str(o)],V.toolset_env(e)); print(v,a,'compile',c.returncode,'link',r.returncode,(r.stdout or '')[:900])
