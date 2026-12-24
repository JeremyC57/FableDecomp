# jmpscan.py TARGET: every place in Fable.exe's code section with a 5-byte jump (E9) to TARGET, with the landed row or manifest function it stands in
import os,sys,struct,re,bisect,json
T=int(sys.argv[1],16); d=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',d,0x3c)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]
own={int(l.split('\t')[0],16):l.split('\t')[1] for l in open('rebuild/oracles/self_symbols.tsv').read().splitlines() if re.match(r'[0-9a-f]{8}\t',l)}; A=sorted(own); k=0
for i in range(n):
    nm,vs,va,rs,rp,*_=struct.unpack_from('<8sIIIIIIHHI',d,o+40*i)
    if not _[-1]&0x20: continue
    s=d[rp:rp+min(vs,rs)]; b=va+0x400000; print(nm.rstrip(b'\0').decode(),'%08x..%08x'%(b,b+len(s)))
    for m in re.finditer(b'(?=\xe9)',s):
        j=m.start()
        if j+5<=len(s) and b+j+5+struct.unpack_from('<i',s,j+1)[0]==T:
            v=b+j; q=A[bisect.bisect_right(A,v)-1]; k+=1; print('%08x'%v,'START' if v in own else 'in %08x +0x%x'%(q,v-q),own[q][:90],'| before',s[max(0,j-3):j].hex(),'after',s[j+5:j+8].hex())
print(k,'jumps to %08x'%T)
