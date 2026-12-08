import sys,re
names={}
for l in open('/home/user/FableDecomp/ghidra_out/fablewin_pdb_names.tsv',errors='replace'):
    p=l.rstrip('\n').split('\t')
    if len(p)>=2:
        try: names[int(p[0],16)]=p[1]
        except: pass
import struct
exe=open('/opt/fable_lane/dl/debug_owner/FableWin.exe','rb').read()
pe=struct.unpack_from('<I',exe,0x3c)[0]; ns=struct.unpack_from('<H',exe,pe+6)[0]; osz=struct.unpack_from('<H',exe,pe+20)[0]
ib=struct.unpack_from('<I',exe,pe+24+28)[0]; secs=[]
for i in range(ns):
    o=pe+24+osz+40*i; vs,va,rs,ro=struct.unpack_from('<IIII',exe,o+8); secs.append((ib+va,vs,ro))
def rd(a,n):
    for b,vs,ro in secs:
        if b<=a<b+vs: return exe[ro+a-b:ro+a-b+n]
def follow(a):
    for _ in range(3):
        if a in names: return names[a]
        x=rd(a,5)
        if x and x[0]==0xe9: a=(a+5+struct.unpack_from('<i',x,1)[0])&0xffffffff
        else: break
    return names.get(a,hex(a))
lo,hi=int(sys.argv[2],16),int(sys.argv[3],16)
for l in open(sys.argv[1]):
    m=re.match(r'([0-9a-f]{8}) ',l)
    if not m: continue
    a=int(m.group(1),16)
    if a<lo or a>=hi: continue
    t=l.rstrip()[:110]
    c=re.search(r'call 0x([0-9a-f]+)',l)
    if c:
        n=follow(int(c.group(1),16))
        if n is None:
            # follow a jmp thunk
            n='?'
        t=l.split(None,2)[0]+' call '+n[:150]
    print(t)
