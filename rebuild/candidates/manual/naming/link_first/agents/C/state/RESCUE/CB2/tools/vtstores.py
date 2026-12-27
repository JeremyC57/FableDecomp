"""vtstores.py TABLE.. (hex) : every place in Fable.exe's code that holds the table address, with the landed row in front; and callsites of VA.. given as call:VA"""
import os,struct,sys,bisect
d=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',d,0x3c)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]
vs,rv,rs,ro=struct.unpack_from('<IIII',d,o+8); S={}
for l in open('rebuild/oracles/self_symbols.tsv'):
    q=l.rstrip('\n').split('\t')
    if len(q)>1 and len(q[0])==8 and q[0][0]=='0': S[int(q[0],16)]=q[1]
K=sorted(S)
def row(v): i=bisect.bisect(K,v)-1; return '%08x+%x %s'%(K[i],v-K[i],S[K[i]][:110])
for a in sys.argv[1:]:
    if a.startswith('call:'):
        t=int(a[5:],16); print(a)
        for p in range(ro,ro+rs-5):
            if d[p] in(0xe8,0xe9) and p-ro+rv+0x400005+struct.unpack_from('<i',d,p+1)[0]==t: print('  ',hex(p-ro+rv+0x400000),row(p-ro+rv+0x400000))
        n=d.find(struct.pack('<I',t)); print('   data/immediate',[hex(n)] if n>=0 else 'none')
    else:
        b=struct.pack('<I',int(a,16)); p=ro; print(a)
        while 1:
            p=d.find(b,p,ro+rs)
            if p<0: break
            v=p-ro+rv+0x400000; print('  ',hex(v),row(v)); p+=1
