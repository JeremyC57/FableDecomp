"""refs.py REGEX OBJ.. : who refers to the symbols of an object that match REGEX: section (its function), and weak aliases with the symbol as default"""
import sys,struct,re
for p in sys.argv[2:]:
    d=open(p,'rb').read(); n=struct.unpack_from('<H',d,2)[0]; so,ns,oh=struct.unpack_from('<IIH',d,8); st=so+18*ns
    nm=lambda q:q.rstrip(b'\0').decode('latin-1') if q[:4]!=b'\0\0\0\0' else (lambda o:d[o:d.index(b'\0',o)].decode('latin-1'))(st+struct.unpack_from('<I',q,4)[0])
    N={};sec={};W=[];i=0
    while i<ns:
        o=so+18*i; v,s,t,c,a=struct.unpack_from('<IhHBB',d,o+8); N[i]=(nm(d[o:o+8]),s,c)
        if s>0 and c==2 and s not in sec: sec[s]=N[i][0]
        if c==105: W.append((N[i][0],struct.unpack_from('<I',d,o+18)[0]))
        i+=1+a
    T={i for i,x in N.items() if re.search(sys.argv[1],x[0])}; out=[]
    for k in range(n):
        o=20+oh+40*k; pr=struct.unpack_from('<I',d,o+24)[0]; nr=struct.unpack_from('<H',d,o+32)[0]
        for j in range(nr):
            r,s,t=struct.unpack_from('<IIH',d,pr+10*j)
            if s in T: out.append('%s+%x -> %s'%(sec.get(k+1,d[o:o+8].rstrip(b'\0').decode()),r,N[s][0][:60]))
    out+=['weak %s = %s'%(w,N[s][0][:60]) for w,s in W if s in T]
    print(p.rsplit('/',1)[1][:8],'defined',sum(1 for i in T if N[i][1]>0),'referred to by',len(out),out[:4])
