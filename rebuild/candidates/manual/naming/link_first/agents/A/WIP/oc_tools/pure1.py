import struct,sys
d=open(sys.argv[1],'rb').read(); pe=struct.unpack_from('<I',d,0x3c)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]
S=[(x[0].rstrip(b'\0'),x[2]+0x400000,min(x[1],x[3]) or x[3],x[4]) for x in (struct.unpack_from('<8sIIII',d,o+40*i) for i in range(n))]
P=struct.pack('<I',0xBFEA08); text=[s for s in S if s[0]==b'.text'][0]; T=d[text[3]:text[3]+text[2]]
runs=[]
for nm,va,sz,rp in S:
    if nm==b'.text': continue
    k=rp
    while k<rp+sz-3:
        if d[k:k+4]==P:
            j=k
            while d[j:j+4]==P: j+=4
            runs.append((va+k-rp,(j-k)//4)); k=j
        else: k+=4
print('runs',len(runs))
for a,l in runs:
    if l>2: continue
    refs=[];p=struct.pack('<I',a);i=T.find(p)
    while i>=0: refs.append(hex(text[1]+i)); i=T.find(p,i+1)
    # the word after the run: a code pointer means the table goes on
    off=[rp+a-va for nm,va,sz,rp in S if va<=a<va+sz][0]; nx=struct.unpack_from('<I',d,off+4*l)[0]
    goes=text[1]<=nx<text[1]+text[2]
    if refs and not goes: print(hex(a),'run',l,'next',hex(nx),refs[:6])
