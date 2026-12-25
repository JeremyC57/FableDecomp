import os,struct,sys,re
x=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',x,60)[0]; n=struct.unpack_from('<H',x,pe+6)[0]; o=pe+24+struct.unpack_from('<H',x,pe+20)[0]
secs=[struct.unpack_from('<IIII',x,o+40*i+8) for i in range(n)]
nm={}
for l in open(os.environ['W']+'/rebuild/oracles/self_symbols.tsv',encoding='latin-1'):
    f=l.rstrip().split('\t'); nm[f[0]]=f[1] if len(f)>1 else ''
ad=sorted(int(k,16) for k in nm if re.fullmatch('[0-9a-f]{8}',k))
import bisect
for t in sys.argv[1:]:
    T=int(t,16); print('==',t,nm.get(t))
    vs,va,rs,rp=secs[0]
    for op in (0xe8,0xe9):
        i=rp
        while True:
            i=x.find(bytes([op]),i,rp+rs-5)
            if i<0: break
            a=0x400000+va+i-rp
            if (a+5+struct.unpack_from('<i',x,i+1)[0])&0xffffffff==T:
                k=bisect.bisect_right(ad,a)-1; print('  %s %08x in %08x %s'%('call' if op==0xe8 else 'jmp',a,ad[k],nm['%08x'%ad[k]][:110]))
            i+=1
