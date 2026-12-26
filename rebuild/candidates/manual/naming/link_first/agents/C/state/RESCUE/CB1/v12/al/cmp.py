import sys,os,struct
"""cmp.py ROW...: every COMDAT/section function of HEAD's object and the new one: only-in-one, size, bytes, relocs, characteristics except alignment"""
def rd(p):
    d=open(p,'rb').read(); n,=struct.unpack_from('<H',d,2); ps,ns=struct.unpack_from('<II',d,8); st=ps+18*ns; so=20+struct.unpack_from('<H',d,16)[0]
    nm=lambda b:(d[st+struct.unpack('<I',b[4:])[0]:].split(b'\0',1)[0] if b[:4]==b'\0'*4 else b.rstrip(b'\0')).decode('latin-1')
    syms={}; i=0; order=[]
    while i<ns:
        e=d[ps+18*i:ps+18*i+18]; v,s,t,c,x=struct.unpack('<IhHBB',e[8:]); a=d[ps+18*i+18:ps+18*i+36] if x else b''; syms[i]=(nm(e[:8]),v,s,c,x,a); order.append(i); i+=1+x
    sel={}; 
    for i in order:
        q=syms[i]
        if q[3]==3 and q[4] and q[1]==0 and q[2]>0 and q[2] not in sel: sel[q[2]]=q[5][14]
    r={}
    for i in order:
        q=syms[i]
        if q[3]==2 and q[2]>0:
            h=d[so+40*(q[2]-1):so+40*q[2]]; vs,va,sz,pr,prel,pl,nr,nl,ch=struct.unpack('<IIIIIIHHI',h[8:])
            rel=[]
            for k in range(nr):
                o,si,ty=struct.unpack_from('<IIH',d,prel+10*k); w=syms[si]; rel.append((o,ty,w[0] if w[3]==2 else '.'+w[0]))
            r[q[0]]=(q[1],sz,d[pr:pr+sz] if pr else b'',tuple(rel),ch&~0xf00000,(ch>>20)&15,sel.get(q[2]))
    return r
L=os.environ['L']; F=L+'/v12/al/'
for a in sys.argv[1:]:
    o=rd(F+'obj_old/%s.obj'%a); n=rd(F+'obj/%s.obj'%a); print('==',a,len(o),len(n)); 
    for k in sorted(set(o)|set(n)):
        if k not in n: print('  gone ',k[:110],'sel',o[k][6])
        elif k not in o: print('  new  ',k[:110],'size',n[k][1],'sel',n[k][6],'align',n[k][5])
        else:
            x=o[k]; y=n[k]; w=[t for t,i in (('off',0),('size',1),('bytes',2),('rel',3),('flags',4),('sel',6)) if x[i]!=y[i]]
            if x[5]!=y[5]: w.append('align %d->%d'%(1<<x[5]-1 if x[5] else 0,1<<y[5]-1 if y[5] else 0))
            if w: print('  diff ',k[:110],w)
