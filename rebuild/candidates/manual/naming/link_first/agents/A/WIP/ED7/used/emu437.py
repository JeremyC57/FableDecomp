"""emu437.py : 00437210 v its copy in 00646762 with a virtual function that writes its result (emu2.py's stub leaves the caller's local unwritten)"""
import sys,os; sys.argv=sys.argv[:1]; sys.path.insert(0,os.environ['KEEP']+'/used'); from emu2 import *
import random
ST=M.CODE+0xF8000; n='?GetVStringExtents@CFontBank@@QBE?AVC2DExtentsF@@ABVCWideString@@@Z'; h=0x437210; L=flen(h)[0]; d=Ob(L7+'w/used/obj/00646762.obj').code(n)[0]
fill=E.fill
def put(seed,val):
    s=E; fill(seed); r=random.Random(seed*7+1); t=M.ARE+0x100; a=bytearray(s.arena)
    struct.pack_into('<I',a,s.this-M.ARE,t); struct.pack_into('<I',a,0x104,ST); s.arena=bytes(a); s.u.mem_write(M.ARE,s.arena); s.fc[seed]=(s.arena,s.heap0,s.args,s.this)
    x,y=val(r); s.u.mem_write(ST,b'\x8b\x44\x24\x04'+b'\xc7\x00'+x+b'\xc7\x40\x04'+y+b'\xc2\x0c\x00'); s.u.ctl_flush_tb()
for name,val in(('finite floats',lambda r:[struct.pack('<f',r.choice((0,1,-1,r.uniform(-900,900),r.uniform(-1e30,1e30),1e-42))) for _ in '12']),('infinities and quiet not-a-numbers',lambda r:[struct.pack('<I',r.choice((0x7f800000,0xff800000,0x7fc00000,0xffc12345))) for _ in '12']),('signalling not-a-numbers',lambda r:[struct.pack('<I',r.choice((0x7f812345,0xffa00001))) for _ in '12'])):
    E.fill=lambda seed: put(seed,val); E.fc.clear(); E.seed=None; print(name,M.compare(E,h,'00646762',n,rd(h,L),d,'eax'))
