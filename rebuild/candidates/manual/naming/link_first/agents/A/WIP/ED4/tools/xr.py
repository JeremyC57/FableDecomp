"""xr.py ADDR... : every call/jump (E8/E9 rel32, 0F8x) and every absolute dword in Fable.exe that reaches an address, with the landed row it lies in"""
import os,sys,struct,re,glob,bisect
d=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',d,60)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]
SE=[(d[o+40*i:o+40*i+8].rstrip(b'\0').decode(),)+struct.unpack_from('<IIII',d,o+40*i+8) for i in range(n)]
K=sorted(int(f[-12:-4],16) for f in glob.glob('rebuild/src/compiled/*/*/*.cpp') if re.search('_[0-9a-f]{8}.cpp$',f))
T={int(a,16) for a in sys.argv[1:]}; hit={t:[] for t in T}
for nm,vs,va,rs,rp in SE:
    b=d[rp:rp+rs]; base=0x400000+va
    if nm=='.text':
        for op in (0xe8,0xe9):
            i=b.find(bytes([op]))
            while i>=0 and i+5<=len(b):
                t=(base+i+5+struct.unpack_from('<i',b,i+1)[0])&0xffffffff
                if t in T: hit[t].append(('call' if op==0xe8 else 'jmp',base+i))
                i=b.find(bytes([op]),i+1)
    for t in T:
        p=struct.pack('<I',t); i=b.find(p)
        while i>=0: hit[t].append(('abs '+nm,base+i)); i=b.find(p,i+1)
for a in sys.argv[1:]:
    print(a,[(k,'%08x'%x,'in %08x'%K[bisect.bisect_right(K,x)-1] if 'text' in k or k in('call','jmp') else '') for k,x in hit[int(a,16)]])
