"""xr.py VA.. : who refers to the address in Fable.exe: call / jmp rel32 in .text (row that contains it) and 32-bit words in all sections"""
import sys,os,bisect; A=sys.argv[1:]; sys.argv=sys.argv[:1]; sys.path.insert(0,os.environ['KEEP']); from lib7 import *
ROW=sorted(int(a,16) for a in C()); ts=SEC[0]; base=ts[1]+0x400000; txt=rd(base,ts[0]); allb=[(s[1]+0x400000,rd(s[1]+0x400000,min(s[0],s[2]) or 1)) for s in SEC]
want={int(a,16):[] for a in A}; i=0
for op in(b'\xe8',b'\xe9'):
    i=txt.find(op)
    while i>=0 and i+5<=len(txt):
        t=(base+i+5+struct.unpack_from('<i',txt,i+1)[0])&0xffffffff
        if t in want: want[t].append(('call' if op==b'\xe8' else 'jmp',base+i))
        i=txt.find(op,i+1)
for va,b in allb:
    for t in want:
        p=struct.pack('<I',t); i=b.find(p)
        while i>=0: want[t].append(('word',va+i)); i=b.find(p,i+1)
nm=lambda v:(lambda r:'%08x %s'%(r,C()['%08x'%r].get('Method') or C()['%08x'%r].get('Name') or C()['%08x'%r]['Source'].split('/')[-1][:-13]))(ROW[max(0,bisect.bisect_right(ROW,v)-1)])
for t in want: print('%08x'%t,len(want[t]),'; '.join('%s %08x in %s'%(k,v,nm(v) if base<=v<base+len(txt) else 'data') for k,v in want[t][:6]))
