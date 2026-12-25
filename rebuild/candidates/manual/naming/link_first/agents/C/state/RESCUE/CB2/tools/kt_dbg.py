"""kt_dbg.py KIT ROW.. : kit_tests.py with the messages of a failing compiler or linker call (same env S, W, FABLE_ROOT)"""
import os,sys
p=os.environ['LT']+'/link_first/coordinator/kit_tests.py'; t=open(p).read()
t=t.replace("V.run_tool=_rt\n","""V.run_tool=_rt
def _show(f):
    def g(*a,**k):
        r=f(*a,**k)
        if r.returncode: print('\\n'.join(l for l in (r.stdout+r.stderr).split('\\n') if 'error' in l)[:2500])
        return r
    return g
V.run_tool=_show(_rt); V.cl=_show(V.cl)
""",1)
exec(compile(t,p,'exec'))
