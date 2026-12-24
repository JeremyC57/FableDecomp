"""copiesof.py OUTDIR HOME.obj SYMBOL ROW...: HEAD object of every row; its copy of SYMBOL against the home object's with comdat_cmp.py"""
import sys,os,subprocess
from concurrent.futures import ThreadPoolExecutor
H,S,R=sys.argv[2],sys.argv[3],sys.argv[4:]; sys.argv=sys.argv[:2]; sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
import cmpcopies as C
T=os.environ['LT']+'/coordinator/kit/comdat_cmp.py'
def one(a):
    try: o=C.cc(a,'head')
    except Exception as e: return a,'ERR %s'%e
    if not o: return a,'NO OBJECT'
    if S.encode() not in open(o,'rb').read(): return a,'-'
    r=subprocess.run(['python3',T,S,o,H],capture_output=True,text=True); t=(r.stdout+r.stderr).strip(); return a,('-' if 'no definition' in t else t.split('\n')[-1][:150])
with ThreadPoolExecutor(2) as E:
    n=0
    for a,v in E.map(one,R):
        if v=='-': n+=1
        else: print(a,v,flush=True)
    print('rows without it',n)
