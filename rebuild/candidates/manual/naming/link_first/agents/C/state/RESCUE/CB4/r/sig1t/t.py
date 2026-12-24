import sys,os,glob
src=open(os.environ['L']+'/tools/q.py').read()
K='x';rows=[]
exec(src[:src.index('K=sys.argv')]); exec(src[src.index('sys.path'):src.index('P=pickle')]); exec(src[src.index('def secs'):src.index('import census_pairs')])
import subprocess,struct
D=sys.argv[1]; fl=sys.argv[2].split()
for f in sys.argv[3:]:
    o=D+'/'+f+'.obj'; 
    if os.path.exists(o): os.remove(o)
    r=subprocess.run(['timeout','120','nice','python3','-I',LT+'/c32x/fx/cc.py',D+'/'+f+'.cpp',o]+fl,capture_output=True,text=True)
    if not os.path.exists(o): print(f,'FAIL',(r.stdout+r.stderr)[:600]); continue
    print(f,[(k[1][:60],len(v[0])) for k,v in secs(o).items() if k[0].startswith('.text')])
