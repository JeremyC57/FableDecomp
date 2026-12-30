"""garb.py: at every unnoticed store the instruction writes another value (esp, -1 or 0x11..) in place of nothing: the test still passes = the value is not read; it fails = the place held the right value before -> garb.tsv"""
import sys,re,subprocess
sys.argv=['x']
import ctl
from ctl import *
o=open('garb.tsv','w')
for l in open('ctl.log'):
    m=re.match(r'(\w{8}) size.*not noticed: (.*)',l)
    if not m or m[2]=='none':continue
    r=m[1];P=[p for p in eval(m[2]) if p.split()[1]=='store']
    if not P:continue
    x,mp,inc=exe(r);b=x.read_bytes();a,e=place(r,mp,inc);of=off(b,a);y=x.with_suffix('.c.exe')
    for p in P:
        at=int(p[1:].split()[0],16);i=of+at;d=bytearray(b);op=d[i]
        if op==0xa3:o.write('%s\t%s\t%s\n'%(r,p,'other form'));continue
        if op in(0x89,0x88):d[i+1]=d[i+1]&0xc7|(0x20)      # esp / ah
        elif op==0x83 and d[i+1]>>3&7==4:
            n=2+(1 if d[i+1]&7==4 else 0)+(1 if d[i+1]>>6==1 else 4 if d[i+1]>>6==2 else 0);d[i+1]=d[i+1]&0xc7|8;d[i+n]=0xff
        elif op==0xc7:n=len(d);k=2+(1 if d[i+1]&7==4 else 0)+(1 if d[i+1]>>6==1 else 4 if d[i+1]>>6==2 else 0);d[i+k:i+k+4]=b'\x11\x11\x11\x11'
        elif op==0xc6:k=2+(1 if d[i+1]&7==4 else 0)+(1 if d[i+1]>>6==1 else 4 if d[i+1]>>6==2 else 0);d[i+k]=0 if d[i+k] else 0x11
        else:o.write('%s\t%s\t%s\n'%(r,p,'other form'));continue
        y.write_bytes(d)
        try:q=subprocess.run([V.WINE,str(y)],capture_output=True,text=True,errors='replace',env=E,timeout=8);g=q.returncode==0 and 'FAIL' not in q.stdout and bool(re.search(tg.pat(r),q.stdout))
        except subprocess.TimeoutExpired:g=False
        o.write('%s\t%s\t%s\n'%(r,p,'not read' if g else 'read'))
    o.flush()
print('GARBDONE')
