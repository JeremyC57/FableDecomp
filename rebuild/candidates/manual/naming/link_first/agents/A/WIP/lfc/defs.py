# defs.py OBJ PART : functions of an object whose name holds PART: section selection, size, and whether a relocation outside .debug refers to them
import sys,struct
o=open(sys.argv[1],'rb').read();w=sys.argv[2].encode();SEL={0:'strong',1:'NODUP',2:'ANY'}
ns,_,sp,nn,oh,_=struct.unpack_from('<HIIIHH',o,2);st=sp+18*nn;i=0;sel={};S=[]
while i<nn:
    e=o[sp+18*i:sp+18*i+18];na=e[17];nm=e[:8].rstrip(b'\0') if e[:4]!=b'\0'*4 else o[st+struct.unpack_from('<I',e,4)[0]:].split(b'\0',1)[0]
    sec=struct.unpack_from('<h',e,12)[0]
    if e[16]==3 and na and sec>0: sel[sec]=o[sp+18*(i+1)+14]
    S.append((i,nm,sec)); i+=1+na
use={}
for k in range(ns):
    h=o[20+oh+40*k:][:40];nm=h[:8].rstrip(b'\0');rp,=struct.unpack_from('<I',h,24);nr,=struct.unpack_from('<H',h,32)
    if nm.startswith(b'.debug'): continue
    for r in range(nr): use.setdefault(struct.unpack_from('<I',o,rp+10*r+4)[0],0); use[struct.unpack_from('<I',o,rp+10*r+4)[0]]+=1
for i,nm,sec in S:
    if w in nm: print(' ',nm.decode()[:70],SEL.get(sel.get(sec,0)) if sec>0 else 'external','size',struct.unpack_from('<I',o,20+oh+40*(sec-1)+16)[0] if sec>0 else '-','used',use.get(i,0))
