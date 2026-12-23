import sys,struct
# sel.py OBJ SYMBOL: COMDAT selection of the symbol's section
o,s=sys.argv[1:3]; d=open(o,'rb').read(); so,n=struct.unpack_from('<II',d,8); st=so+18*n
nm=lambda b: b.rstrip(b'\0').decode() if b[:4]!=b'\0'*4 else d[st+struct.unpack('<I',b[4:])[0]:].split(b'\0',1)[0].decode()
i=0; sel={}; hit=None
while i<n:
    e=d[so+18*i:so+18*i+18]; v,sec,ty,cl,ax=struct.unpack('<IhHBB',e[8:])
    if ax and cl==3 and sec>0 and v==0 and sec not in sel: sel[sec]=d[so+18*(i+1)+14]
    if nm(e[:8])==s: hit=sec
    i+=1+ax
print(o.split('/')[-1],s,'section',hit,'selection',{1:'NODUPLICATES',2:'ANY',0:'NONE'}.get(sel.get(hit),sel.get(hit)))
