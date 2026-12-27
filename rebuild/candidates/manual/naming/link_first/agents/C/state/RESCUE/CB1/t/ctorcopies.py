"""ctorcopies.py SYMBOL OBJ...: how each object has SYMBOL: undefined (a call), strong or pick-any copy with its size, or not at all"""
import sys,struct
sy=sys.argv[1]
for f in sys.argv[2:]:
    d=open(f,'rb').read(); ns=struct.unpack_from('<H',d,2)[0]; p,c=struct.unpack_from('<II',d,8); st=d[p+18*c:]; i=0; sec={}; sel={}; r=[]
    for k in range(ns): sec[k+1]=struct.unpack_from('<I',d,20+40*k+16)[0]
    while i<c:
        o=p+18*i; n=d[o:o+8]; n=(st[struct.unpack('<I',n[4:])[0]:].split(b'\0',1)[0] if n[:4]==b'\0\0\0\0' else n.rstrip(b'\0')).decode('latin1'); v,s,t,cl,ax=struct.unpack_from('<IhHBB',d,o+8)
        if cl==3 and ax and s>0 and v==0 and n.startswith('.'): sel[s]=d[o+18+14]
        if n==sy: r.append('undefined (called)' if s==0 else 'defined, %d bytes, selection %s'%(sec[s],{0:'none',1:'NODUPLICATES',2:'ANY'}.get(sel.get(s,0),sel.get(s))))
        i+=1+ax
    print(f.split('/')[-1],r or 'not in the object')
