"""refs.py : places in Fable.exe that store the stream tables or call the expanded functions, with the landed row that holds the place"""
import struct,bisect,re
S='/tmp/claude-0/s/912842151751/scratchpad/'; d=open(S+'dl/game/Fable The Lost Chapters/Fable.exe','rb').read(); pe=struct.unpack_from('<I',d,60)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]
rows=sorted(set(int(m,16) for m in re.findall(r"Address = '([0-9a-f]{8})'",open(S+'wt_cb2_g/rebuild/build_candidates.ps1',encoding='utf-8-sig').read())))
nm={}
for l in open(S+'wt_cb2_g/rebuild/oracles/self_symbols.tsv'):
    q=l.split('\t'); nm[q[0]]=q[1]
def own(a): r=rows[bisect.bisect_right(rows,a)-1]; return '%08x'%r
T={0x129a69c:'table CDataStream',0x129a6b0:'table CDataInputStream',0x123675c:'table CMemoryDataInputStream',0x129a788:'table CMemoryDataOutputStream'}; C={0x993af0:'??0CDataStream',0x993b20:'??0CDataInputStream()',0x993b50:'??0CDataInputStream(p,l,l)',0x994570:'OpenMemorySource',0x994b40:'GetLength',0x995e70:'PeekData',0x993b10:'~CDataStream'}
R={}
vs,va,rs,rp=struct.unpack_from('<IIII',d,o+8); s=d[rp:rp+rs]
for v,t in T.items():
    j=-1
    while (j:=s.find(struct.pack('<I',v),j+1))>=0: R.setdefault(t,[]).append(0x400000+va+j)
for k in range(len(s)-5):
    if s[k] in (0xe8,0xe9):
        t=0x400000+va+k+5+struct.unpack_from('<i',s,k+1)[0]
        if t in C: R.setdefault('call '+C[t],[]).append(0x400000+va+k)
for t in sorted(R):
    f={}
    for a in R[t]: f.setdefault(own(a),[]).append(a)
    print(t,len(R[t]),'in',len(f)); print('   ',' '.join('%s'%(r) for r in f)[:600])
