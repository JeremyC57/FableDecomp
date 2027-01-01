"""wrong7.py STAGE KIT_VARIANTS.py : wrong variants of rows; V = {row:[(what, old, new)..]} ; each is compiled with the row's flags and must fail the row's test. Result lines `row variant verdict`"""
import sys; sys.path.insert(0,__file__.rsplit('/',1)[0]); from lib7 import *; import shutil
st=os.path.abspath(sys.argv[1]); ns={}; exec(open(sys.argv[2]).read(),ns); V=ns['V']; out=L7+'w/wr'; shutil.rmtree(out,ignore_errors=True)
for a,vs in V.items():
    s='rebuild/src/compiled/'+C()[a]['Source']; t='rebuild/tests/'+C()[a]['TestSource']
    for i,(w,o,n) in enumerate(vs):
        d='%s/%s_%d'%(out,a,i)
        for p in(s,t):
            q=d+'/'+p; os.makedirs(os.path.dirname(q),exist_ok=True); b=st+'/'+p; b=b if os.path.exists(b) else W+p; x=open(b,encoding='latin1',newline='').read()
            if p==s: assert x.count(o)>=1,(a,w); x=x.replace(o,n)
            open(q,'w',encoding='latin1',newline='').write(x)
        if os.path.isdir(st+'/rebuild/include') : os.symlink(st+'/rebuild/include',d+'/rebuild/include')
        b=comp(d,[a],d+'/on'); r=subprocess.run(['nice','-n','10','python3',K7+'tt7.py',d,a],capture_output=True,text=True,env=dict(os.environ,NOREF='1' if a in ns.get('NR',()) else ''))
        L=[l for l in r.stdout.splitlines() if 'PASS' in l or 'FAIL' in l]; print(a,'|',w,'|','COMPILE FAILS' if b else L[0].strip()[:120] if L else r.stderr[-300:],flush=True)
