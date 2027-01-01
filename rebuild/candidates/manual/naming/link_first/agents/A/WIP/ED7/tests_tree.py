"""tests_tree.py OBJDIR ROW... : verify_and_land.behaviour_of for rows as they stand in the worktree (test alone, then linked with the row's object from OBJDIR)."""
import sys,os,re,tempfile
from pathlib import Path
W=os.environ['W'];os.chdir(W);sys.path[:0]=[W+'/tools/decomp_pipeline'];a_=sys.argv;sys.argv=['x'];import verify_and_land as V;sys.argv=a_
PS=open('rebuild/build_candidates.ps1',encoding='utf-8-sig').read();T=Path(tempfile.mkdtemp(dir=os.environ['L']));e=V.env();bad=0
for a in sys.argv[2:]:
    b=PS[PS.index("Address = '%s'"%a):];b=b[:b.index('    }')];g=lambda n:(re.search(r"\b%s = '([^']*)'"%n,b) or [0,''])[1]
    (T/(a+'.cpp')).write_text(V.vc71(open('rebuild/src/compiled/'+g('Source'),encoding='utf-8').read()),encoding='utf-8')
    r=V.behaviour_of(open('rebuild/tests/'+g('TestSource'),encoding='utf-8').read(),a,g('PassPattern'),T,e,Path(sys.argv[1]+'/'+a+'.obj').absolute()); bad+=r!='PASS'; print(a,str(r)[:600],flush=True)
print(len(sys.argv)-2,'tests,',bad,'not PASS')
