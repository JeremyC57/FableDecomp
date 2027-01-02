"""nrchk.py : the checks of mk.py, varm.py, selflink.py and aligncheck.py on the new rows of a kit. K = folder with src.py (LEAF, NEW), st/ (source and test); the catalog has no entry for them, so paths come from NEW"""
import os,sys,runpy,subprocess; sys.argv=['x']*3; import mk; from mk import K; from src import LEAF,NEW,FLAGS
T=os.path.dirname(os.path.abspath(__file__)); mk.info=lambda a:[NEW[a]['file']+'.cpp',NEW[a]['file']+'_test.cpp',NEW[a]['passp']]
for a in LEAF:
    o=K+'o/%s.obj'%a; e=mk.cc(K+'st/rebuild/src/compiled/'+mk.info(a)[0],o,FLAGS.get(a,())); v=None if e else mk.funcs(o).get(LEAF[a])
    q=subprocess.run(['python3',os.environ['KEEP']+'/runtest.py',o,K+'st/rebuild/tests/'+mk.info(a)[1],mk.info(a)[2],K+'w_'+a],capture_output=True,text=True)
    print(a,e or 'missing' if not v else mk.Z7.eq(v[1],v[2],int(a,16)) or 'EQ','%d bytes'%len(v[1]),'pick-any' if v[0]==2 else 'strong','|',q.stdout.strip()[:200],flush=True)
sys.argv=['varm.py',*LEAF]; runpy.run_path(T+'/varm.py',run_name='__main__'); sys.argv=['x']; runpy.run_path(T+'/selflink.py',run_name='__main__')
