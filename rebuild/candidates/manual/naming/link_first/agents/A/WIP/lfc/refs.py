"""refs.py ADDR.. : direct calls/jumps to ADDR (with the landed function that holds them) and words holding it, in Fable.exe"""
import os,sys,struct,re,bisect
S=os.environ['S']; d=open(S+'/dl/game/Fable The Lost Chapters/Fable.exe','rb').read(); pe=struct.unpack_from('<I',d,0x3c)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]
N={}
for l in open('rebuild/oracles/self_symbols.tsv',errors='replace'):
    p=l.rstrip('\n').split('\t')
    if len(p)>1 and re.fullmatch('0[01][0-9a-f]{6}',p[0]): N[int(p[0],16)]=p[1]
A=sorted({int(x,16) for x in re.findall(r"        Address = '([0-9A-Fa-f]{8})'",open('rebuild/build_candidates.ps1',encoding='utf-8-sig').read())})
own=lambda v:A[bisect.bisect(A,v)-1]
for h in [int(x,16) for x in sys.argv[1:]]:
    print('==','%08x'%h,N.get(h,'')[:110])
    for k in range(n):
        vs,va,rs,rp=struct.unpack_from('<IIII',d,o+40*k+8); ch=struct.unpack_from('<I',d,o+40*k+36)[0]; b=d[rp:rp+rs]; va+=0x400000
        if ch&0x20000000:
            for m in re.finditer(rb'[\xe8\xe9]',b):
                i=m.start()
                if i+5<=len(b) and (va+i+5+struct.unpack_from('<i',b,i+1)[0])&0xffffffff==h: f=own(va+i); print('   call',hex(va+i),'in %08x'%f,N.get(f,'')[:100])
        p=struct.pack('<I',h); i=b.find(p)
        while i>=0: print('   word',hex(va+i)); i=b.find(p,i+1)
