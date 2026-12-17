import sys,struct,subprocess
# rb.py OBJ SYM ADDR : compare SYM bytes (relocs zeroed) with retail oracle bytes
obj,sym,a=sys.argv[1:4]
d=open(obj,'rb').read(); _,nsec,_,symp,nsym,opt,_=struct.unpack_from('<HHIIIHH',d,0); strt=symp+nsym*18
secs=[struct.unpack_from('<8sIIIIIIHHI',d,20+opt+i*40) for i in range(nsec)]
i=0
while i<nsym:
    o=symp+i*18; r=d[o:o+8]
    n=d[strt+struct.unpack_from('<I',r,4)[0]:d.index(b'\0',strt+struct.unpack_from('<I',r,4)[0])].decode('latin1') if r[:4]==b'\0\0\0\0' else r.rstrip(b'\0').decode('latin1')
    val,sec,typ,cls,naux=struct.unpack_from('<IhHBB',d,o+8)
    if n==sym and sec>0: break
    i+=1+naux
else: print('NOSYM'); sys.exit(1)
s=secs[sec-1]; raw=bytearray(d[s[4]:s[4]+s[3]])
for k in range(s[7]):
    ro,_,_=struct.unpack_from('<IIH',d,s[5]+k*10); raw[ro:ro+4]=b'\0\0\0\0'
want=[l.split('\t') for l in open('/tmp/claude-0/s/998039617953/scratchpad/wt_p4c10/rebuild/oracles/auto-re-candidates.tsv') if l.startswith(a+'\t')][0][3].strip()
w=bytes.fromhex(want); g=bytes(raw[val:val+len(w)])
# mask call/abs relocs in want too where ours zeroed
m=bytes(x if raw[val+j:val+j+1]!=b'\0' or True else 0 for j,x in enumerate(w))
print(a, 'len', s[3]-val, len(w), 'EQ' if all(g[j]==w[j] or g[j]==0 for j in range(len(w))) and s[3]-val>=len(w) else 'NE', g.hex(), w.hex())
