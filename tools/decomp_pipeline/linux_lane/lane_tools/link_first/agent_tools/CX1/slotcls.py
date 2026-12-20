# slotcls.py addr... : for each ??_G address, find the vftables (abs32 refs in data) holding it and the RTTI class of each.
import os,sys,struct
d=open(os.environ['FABLE_EXE'],'rb').read()
pe=struct.unpack_from('<I',d,0x3c)[0]; ns=struct.unpack_from('<H',d,pe+6)[0]; osz=struct.unpack_from('<H',d,pe+20)[0]
IB=0x400000; secs=[]
for i in range(ns):
    o=pe+24+osz+40*i; name=d[o:o+8].rstrip(b'\0').decode(); vs,va,rs,ra=struct.unpack_from('<IIII',d,o+8); ch=struct.unpack_from('<I',d,o+36)[0]
    secs.append((name,va,max(vs,rs),ra,ch))
def v2o(v):
    r=v-IB
    for n,va,sz,ra,ch in secs:
        if va<=r<va+sz: return ra+r-va
def o2v(o):
    for n,va,sz,ra,ch in secs:
        if ra<=o<ra+sz: return IB+va+o-ra
def isx(v):
    r=v-IB
    return any(va<=r<va+sz and ch&0x20000000 for n,va,sz,ra,ch in secs)
def u32(v):
    o=v2o(v); return None if o is None else struct.unpack_from('<I',d,o)[0]
def rtti(col):
    try:
        td=u32(col+12); o=v2o(td+8); return d[o:d.index(b'\0',o)].decode()
    except Exception: return None
for a in sys.argv[1:]:
    v=int(a,16); pat=struct.pack('<I',v); i=d.find(pat); out=[]
    while i>=0:
        if i%4==0:
            p=o2v(i)
            # walk back to vftable start: previous dwords are code pointers; the dword before start points to a COL
            s=p
            while isx(u32(s-4) or 0): s-=4
            cls=rtti(u32(s-4) or 0)
            out.append('%08x+%d:%s'%(s,(p-s)//4,cls))
        i=d.find(pat,i+1)
    print(a,len(out),' '.join(out),sep='\t')
