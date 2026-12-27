import sys,struct
d=open(sys.argv[1],'rb').read(); pe=struct.unpack_from('<I',d,60)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]; B=0x400000
sec=[struct.unpack_from('<8sIIII',d,o+40*i) for i in range(n)]
def off(v):
    for nm,vs,va,rs,rp in sec:
        if va<=v-B<va+max(vs,rs) and v-B-va<rs: return rp+v-B-va
tx=[s for s in sec if s[0].startswith(b'.text')][0]
T=[(int(a.split(':')[0],16),int(a.split(':')[1])) for a in sys.argv[2:]]
W={}
for t,k in T:
    w=struct.unpack_from('<%dI'%(k+3),d,off(t)); W[t]=w
    print('%08x'%t,k,'| before %08x'%struct.unpack_from('<I',d,off(t)-4),'|',' '.join('%x'%x for x in w[:k]),'| next',' '.join('%x'%x for x in w[k:]))
    p=struct.pack('<I',t); i=0; r=[]
    while 1:
        i=d.find(p,i)
        if i<0: break
        for nm,vs,va,rs,rp in sec:
            if rp<=i<rp+rs: r.append('%s %08x (%s)'%(nm.rstrip(b'\0').decode(),va+B+i-rp,d[i-2:i].hex()))
        i+=1
    print('   words:',r)
for a,b in [(T[0][0],T[1][0]),(T[0][0],T[3][0]),(T[0][0],T[2][0])]:
    print('%x vs %x differ at'%(a,b),[i for i in range(16) if W[a][i]!=W[b][i]])
