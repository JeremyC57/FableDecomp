"""tabstores.py 0xTABLE.. : every place in the code that stores the class table, with the landed row in front of it"""
import os,struct,re,bisect,sys
S=os.environ['S']
exec(open(S+'/research/pe2/pushstr.py').read().split('\nfor a in')[0])
R=S+'/wt_coord/rebuild/src/compiled'
nm={int(m[1],16):f for p,_,fs in os.walk(R) for f in fs for m in [re.search(r'_([0-9a-f]{8})\.cpp$',f)] if m}; ks=sorted(nm)
lo=0x401000; buf=b''.join(rd(a,0x10000) for a in range(lo,0x1220000,0x10000))
for t in [int(x,16) for x in sys.argv[1:]]:
    n=struct.pack('<I',t); i=buf.find(n); d={}
    while i>=0:
        a=lo+i; k=ks[bisect.bisect_right(ks,a)-1]; d.setdefault(k,[]).append(hex(a)); i=buf.find(n,i+1)
    print(hex(t))
    for k,v in d.items(): print('  ',hex(k),nm[k][:70],len(v),v[:4])
