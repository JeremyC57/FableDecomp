# xcalls.py ADDR..: direct calls / jumps to an address in retail Fable.exe, with the landed function they stand in, and dword references
import struct,bisect,sys
d=open('/opt/fable_retail/Fable.exe','rb').read(); pe=struct.unpack_from('<I',d,60)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]
S=[]
for i in range(n):
    nm,vs,va,rs,rp=struct.unpack_from('<8sIIII',d,o+40*i); S.append((nm.rstrip(b'\0').decode('latin1'),va+0x400000,rs,rp,struct.unpack_from('<I',d,o+40*i+36)[0]))
F=[];N={}
for l in open('LANEROOT/p9_b7/hw/rebuild/manifest/functions.tsv',errors='replace'):
    q=l.split('\t')
    try: a=int(q[0],16)
    except: continue
    F.append(a); N[a]=(q[1]+'::'+q[2])
F.sort()
for T in [int(x,16) for x in sys.argv[1:]]:
    R=[];D=[]
    for nm,va,rs,rp,ch in S:
        c=d[rp:rp+rs]
        if ch&0x20000000:
            for op in (0xe8,0xe9):
                i=c.find(bytes([op]))
                while i>=0:
                    if i+5<=len(c) and (va+i+5+struct.unpack_from('<i',c,i+1)[0])==T: R.append((va+i,op))
                    i=c.find(bytes([op]),i+1)
        p=struct.pack('<I',T); i=c.find(p)
        while i>=0: D.append('%s:%x'%(nm,va+i)); i=c.find(p,i+1)
    print('== %08x'%T,'calls',len(R),'dwords',D[:8])
    for r,op in sorted(R)[:40]:
        f=F[bisect.bisect(F,r)-1]; print('   %x %s in %08x %s'%(r,'call' if op==0xe8 else 'jmp',f,N[f][:90]))
