import struct
exec(open('/tmp/claude-0/s/912842151751/scratchpad/tmp1/pure1.py').read().split('# every address stored')[0])
b_,t=T
R=set()
lo,hi=0x120f000,0x13a0000
for i in range(len(t)-4):
    v=struct.unpack_from('<I',t,i)[0]
    if lo<=v<hi and not v&3: R.add(v)
P=0xbfea08
for a in range(lo,hi-24,4):
    q=rd(a,4)
    if not q or len(q)<4 or struct.unpack('<I',q)[0]!=P or a not in R: continue
    k=1
    while k<6 and dw(a+4*k)==P: k+=1
    if k>=4: print(hex(a),'pure run',k,'referenced inside:',[hex(a+4*j) for j in range(1,k+1) if a+4*j in R],'word before',hex(dw(a-4)))
