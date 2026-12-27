import sys,struct
for f in sys.argv[1:]:
    d=open(f,'rb').read(); n,_,sp,ns,oh=struct.unpack_from('<HIIIH',d,2); st=sp+18*ns; sel={}; F=[]; i=0
    ch=[struct.unpack_from('<I',d,20+oh+40*k+36)[0] for k in range(n)]
    while i<ns:
        nm,val,sec,ty,cl,na=struct.unpack_from('<8sIhHBB',d,sp+18*i)
        if nm[:4]==b'\0\0\0\0': o=st+struct.unpack('<I',nm[4:])[0]; nm=d[o:d.index(b'\0',o)]
        nm=nm.rstrip(b'\0').decode()
        if cl==3 and na and val==0 and sec>0 and sec not in sel: sel[sec]=d[sp+18*(i+1)+14]
        elif sec>0 and ty==0x20 and cl==2: F.append((sec,val,nm))
        i+=1+na
    print('==',f.split('/')[-1]); print('  '+'; '.join('%s[%d%s]'%(nm.split('@@')[0],s,{1:'S',2:'any'}.get(sel.get(s),'?') if ch[s-1]&0x1000 else ' plain') for s,v,nm in sorted(F)))
