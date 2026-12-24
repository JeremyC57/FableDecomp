"""reach.py SYMBOL OBJ...: every relocation of the object that names SYMBOL, by section; `reached` when a section that is neither .debug nor associative to the symbol's own section refers to it"""
import sys,struct
def nmf(d,stb,o):
    if d[o:o+4]==b'\0\0\0\0':
        p=stb+struct.unpack_from('<I',d,o+4)[0]; return d[p:d.index(b'\0',p)].decode('latin1')
    return d[o:o+8].rstrip(b'\0').decode('latin1')
for f in sys.argv[2:]:
    d=open(f,'rb').read(); n,=struct.unpack_from('<H',d,2); st,ns=struct.unpack_from('<II',d,8); stb=st+18*ns; N={};ass={};i=0;sec={};lead={}
    while i<ns:
        nm=nmf(d,stb,st+18*i); v,s,t,c,a=struct.unpack_from('<IhHBB',d,st+18*i+8); N[i]=nm
        if c==3 and a and v==0 and s>0 and s not in sec:
            sec[s]=nm; num,sel=struct.unpack_from('<HB',d,st+18*(i+1)+12)
            if sel==5: ass[s]=num
        elif c==2 and s>0: lead.setdefault(s,nm)
        i+=1+a
    own=[s for s,x in lead.items() if x==sys.argv[1]]; hit=[]
    for s in range(1,n+1):
        o=20+40*(s-1); rr,=struct.unpack_from('<I',d,o+24); nr,=struct.unpack_from('<H',d,o+32)
        for k in range(nr):
            if N[struct.unpack_from('<I',d,rr+10*k+4)[0]]==sys.argv[1]: hit.append((s,sec.get(s),lead.get(s),ass.get(s)))
    bad=[h for h in hit if not (h[1] or '').startswith('.debug') and h[3] not in own and h[0] not in own]
    print(f.split('/')[-1],'copy in object' if own else 'NO COPY','reached' if bad else 'not reached',hit)
