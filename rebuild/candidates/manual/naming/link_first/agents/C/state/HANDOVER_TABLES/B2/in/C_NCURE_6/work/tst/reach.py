"""reach.py: is each place that no test noticed reached at all? its first byte becomes int3; the test still passes = never reached -> reach.tsv"""
import sys,re,subprocess
sys.argv=['x']
import ctl
from ctl import *
o=open('reach.tsv','w')
for l in open('ctl.log'):
    m=re.match(r'(\w{8}) size.*not noticed: (.*)',l)
    if not m or m[2]=='none':continue
    r=m[1]
    x,mp,inc=exe(r);b=x.read_bytes();a,e=place(r,mp,inc);of=off(b,a);y=x.with_suffix('.c.exe');done={}
    for p in eval(m[2]):
        at=int(p[1:].split()[0],16)
        if at not in done:
            d=bytearray(b);d[of+at]=0xcc;y.write_bytes(d)
            try:q=subprocess.run([V.WINE,str(y)],capture_output=True,text=True,errors='replace',env=E,timeout=8);done[at]=q.returncode==0 and 'FAIL' not in q.stdout and bool(re.search(tg.pat(r),q.stdout))
            except subprocess.TimeoutExpired:done[at]=False
        o.write('%s\t%s\t%s\n'%(r,p,'never' if done[at] else 'reached'))
    o.flush()
print('REACHDONE')
