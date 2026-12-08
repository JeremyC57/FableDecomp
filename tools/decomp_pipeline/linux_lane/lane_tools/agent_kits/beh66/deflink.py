# deflink.py obj...: every defined external symbol per object, with its COMDAT selection (0 = not COMDAT); prints duplicates that a link
# would reject (a non-COMDAT definition in two objects, or selection 1 NODUPLICATES) and, with -s SYM, each definer of SYM.
import sys,struct,collections
args=sys.argv[1:]; show=None
if args[:1]==['-s']: show=args[1]; args=args[2:]
defs=collections.defaultdict(list)
for o in args:
    d=open(o,'rb').read(); ns=struct.unpack_from('<H',d,2)[0]; symp,nsym=struct.unpack_from('<II',d,8); oh=struct.unpack_from('<H',d,16)[0]
    strt=symp+nsym*18; sel={}; size={}
    i=0
    syms=[]
    while i<nsym:
        e=d[symp+i*18:symp+i*18+18]
        nm=e[:8]; name=d[strt+struct.unpack_from('<I',nm,4)[0]:].split(b'\0')[0].decode('latin1') if nm[:4]==b'\0\0\0\0' else nm.rstrip(b'\0').decode('latin1')
        val,sec,typ,cls,naux=struct.unpack_from('<IhHBB',e,8)
        if cls==3 and naux and sec>0:   # section symbol: aux has the selection
            a=d[symp+(i+1)*18:symp+(i+1)*18+18]; sz=struct.unpack_from('<I',a,0)[0]; s=a[14]
            ch=struct.unpack_from('<I',d,20+oh+40*(sec-1)+36)[0]
            if ch&0x1000: sel[sec]=s; size[sec]=sz
        syms.append((name,sec,cls)); i+=1+naux
    for name,sec,cls in syms:
        if cls==2 and sec>0: defs[name].append((o.split('/')[-1],sel.get(sec,0),size.get(sec)))
bad=0
for n,l in defs.items():
    if len(l)>1 and any(s in (0,1) for _,s,_ in l): bad+=1; print('DUP',n,l)
if show: print(show,defs.get(show))
print('definers',len(args),'duplicates',bad)
