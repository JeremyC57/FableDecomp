"""locals.py NAME : the parameters and locals (name, frame offset) of a function of FableWin.pdb, from the object's symbols"""
import sys,os,struct; S=os.environ['S']; sys.path[:0]=[S+'/oc']; import srclines as Q
P=Q.Pdb(S+'/pdb/debug tlc/FableWin.pdb'); M=P.modules(); F=[l.rstrip('\r\n').split('\t') for l in open(os.environ['W'].rstrip('/')+'/ghidra_out/fablewin_obj_functions.tsv',encoding='latin1')]
ob=next(q[0].lower() for q in F if len(q)>6 and q[5]==sys.argv[1]); sn,sy,_,_=M[ob]; b=P.stream(sn)[:sy]; i=4; on=False; d=0
while i+4<=len(b):
    n,t=struct.unpack_from('<2H',b,i); x=b[i+4:i+2+n]; i+=2+n
    if t in (0x110f,0x1110): on=x[35:].split(b'\0')[0].decode('latin1')==sys.argv[1]; d=1 if on else 0
    elif on and t==0x1103: d+=1
    elif on and t==6: d-=1; on=d>0
    elif on and t==0x110b: o,ty=struct.unpack_from('<iI',x); print('  '*d+x[8:].split(b'\0')[0].decode('latin1'),hex(o),hex(ty))
    elif on and t in (0x1108,0x1107): print('  '*d+'kind',hex(t),x[:40])
