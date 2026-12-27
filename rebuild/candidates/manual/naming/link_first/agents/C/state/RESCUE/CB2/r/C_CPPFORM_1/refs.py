"""refs.py ADDR.. : every stored value or E8/E9 target ADDR in Fable.exe, with the landed function that holds it"""
import os,sys,struct,re,bisect
S=os.environ['S'];W=S+'/wt_cb2_h'; d=open(S+'/dl/game/Fable The Lost Chapters/Fable.exe','rb').read()
pe=struct.unpack_from('<I',d,60)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; so=pe+24+struct.unpack_from('<H',d,pe+20)[0]; secs=[struct.unpack_from('<8sIIII',d,so+40*i) for i in range(n)]
B={}
for l in open(W+'/rebuild/oracles/auto-re-candidates.tsv'):
    q=l.split('\t')
    if len(q)>2 and re.fullmatch('[0-9a-f]{8}',q[0]) and q[2].isdigit(): B[int(q[0],16)]=(int(q[2]),q[1])
SS={int(l[:8],16):l.split('\t')[1] for l in open(W+'/rebuild/oracles/self_symbols.tsv') if re.match('[0-9a-f]{8}\t',l)}
K=sorted(B)
def who(v):
    i=bisect.bisect_right(K,v)-1; a=K[i]
    return '%08x %s %s'%(a,SS.get(a,B[a][1])[:110],'' if v<a+B[a][0] else 'BEHIND (%d after end)'%(v-a-B[a][0]))
for x in sys.argv[1:]:
    t=int(x,16); print('==',x,SS.get(t,B.get(t,('',''))[1]))
    for nm,vs,rva,rs,rp in secs:
        b=d[rp:rp+rs]; i=-1
        while (i:=b.find(struct.pack('<I',t),i+1))>=0: print('  value',nm.rstrip(b'\0').decode(),'%08x'%(0x400000+rva+i),who(0x400000+rva+i) if nm.startswith(b'.text') else '')
    nm,vs,rva,rs,rp=secs[0]; b=d[rp:rp+rs]; va=0x400000+rva
    for m in re.finditer(rb'[\xe8\xe9]',b):
        i=m.start()
        if i+5<=len(b) and (va+i+5+struct.unpack_from('<i',b,i+1)[0])&0xffffffff==t: print('  call' if b[i]==0xe8 else '  jmp','%08x'%(va+i),who(va+i))
