import os,struct
M=os.environ['L']+'/v12/sm/'
def sels(p):
    b=open(p,'rb').read(); n,=struct.unpack('<H',b[2:4]); ps,ns=struct.unpack('<II',b[8:16]); st=ps+18*ns
    def nm(r): return b[st+struct.unpack('<I',r[4:])[0]:b.index(b'\0',st+struct.unpack('<I',r[4:])[0])].decode() if r[:4]==b'\0'*4 else r.rstrip(b'\0').decode()
    S={};sec={};i=0
    while i<ns:
        o=ps+18*i; r=b[o:o+18]; v,s,t,c,a=struct.unpack('<IhHBB',r[8:])
        if c==3 and a and s>0 and v==0 and s not in sec: sec[s]=b[o+18+14]
        elif c==2 and s>0: S[nm(r[:8])]=s
        i+=1+a
    f=lambda s: ('comdat',sec.get(s)) if struct.unpack('<I',b[20+40*(s-1)+36:20+40*(s-1)+40])[0]&0x1000 else ('plain',0)
    return {k:f(s) for k,s in S.items()}
for l in open(M+'selfs.tsv').read().split('\n')[1:]:
    if not l: continue
    a,o,n,_=l.split('\t'); o=o.replace('(none) ','')
    try: x=sels(M+'obj_old/%s.obj'%a).get(o)
    except FileNotFoundError: x='NOOBJ'
    y=sels(M+'obj/%s.obj'%a).get(n)
    if x!=y: print(a,x,'->',y,n[:120])
