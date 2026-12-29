import struct,sys
d=open(sys.argv[1],'rb').read(); N=int(sys.argv[2]); pe=struct.unpack_from('<I',d,60)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]
sec=[struct.unpack_from('<IIII',d,o+40*i+8) for i in range(n)]; code=sec[0]; text=d[code[3]:code[3]+code[2]]
pc=struct.pack('<I',0xbfea08); cnt={}
for vs,va,rs,rp in sec[1:]:
    q=rp
    while q<rp+rs-4:
        if d[q:q+4]==pc:
            b=q
            while d[q:q+4]==pc: q+=4
            r=(q-b)//4; cnt[r]=cnt.get(r,0)+1
            if r>=N:
                hits=[]
                for k in range(r-N+1):
                    v=0x400000+va+b-rp+4*k; p=text.find(struct.pack('<I',v)); c=[]
                    while p>=0: c.append(hex(0x400000+code[1]+p)); p=text.find(struct.pack('<I',v),p+1)
                    if c: hits.append((hex(v),c[:4]))
                # a pointer to code just before the start means that the table begins earlier
                if hits: print('run',r,'at',hex(0x400000+va+b-rp),hits)
        else: q+=4
print('runs by length',sorted(cnt.items()))
