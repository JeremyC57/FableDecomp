"""adiff2.py OBJ ADDR SIZE SYMREGEX [N] : diff of the retail function and the function in OBJ, both through capstone; relocated and address operands are masked. FABLE_EXE exported."""
import sys,os,re,struct,difflib,subprocess
from capstone import Cs,CS_ARCH_X86,CS_MODE_32
o,ad,sz,rx=sys.argv[1:5]; ad=int(ad,16); sz=int(sz); N=int(sys.argv[5]) if len(sys.argv)>5 else 90
d=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',d,0x3c)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; oh=struct.unpack_from('<H',d,pe+20)[0]; rb=b''
for i in range(n):
    vs,va,rs,rp=struct.unpack_from('<IIII',d,pe+24+oh+40*i+8)
    if 0x400000+va<=ad<0x400000+va+max(vs,rs): rb=d[rp+ad-0x400000-va:rp+ad-0x400000-va+sz]
b=open(o,'rb').read(); ns,_,ps,nsym,opt=struct.unpack_from('<HIIIH',b,2); st=ps+18*nsym
def nm(e): return b[e[4]:e[4]] if 0 else (b[st+struct.unpack('<I',e[4:8])[0]:].split(b'\0',1)[0] if e[:4]==b'\0\0\0\0' else e[:8].rstrip(b'\0')).decode('latin1')
i=0; hit=None
while i<nsym:
    e=b[ps+18*i:ps+18*i+18]; v,s,t,c,ax=struct.unpack('<IhHBB',e[8:18])
    if s>0 and c==2 and re.search(rx,nm(e)): hit=(nm(e),v,s) if not hit else hit
    i+=1+ax
assert hit,'no symbol'
h=20+opt+40*(hit[2]-1); srs,srp,rp,_,nr=struct.unpack_from('<IIIIH',b,h+16); body=bytearray(b[srp:srp+srs])
for k in range(nr):
    va,sy,ty=struct.unpack_from('<IIH',b,rp+10*k)
    if va+4<=len(body): struct.pack_into('<I',body,va,(struct.unpack_from('<I',body,va)[0]+(0x700000 if ty==6 else 0x100000))&0xffffffff)
body=bytes(body[hit[1]:])
def dis(x,base):
    r=[]; end=len(x)
    for q in Cs(CS_ARCH_X86,CS_MODE_32).disasm(x,base):
        s=q.mnemonic+' '+q.op_str
        if q.mnemonic[0]=='j' or q.mnemonic=='call': s=q.mnemonic+(' M' if re.fullmatch('0x[0-9a-f]+',q.op_str) else ' '+q.op_str)
        s=re.sub(r'0x(\w+)',lambda m:'M' if 0x400000<=int(m[1],16)<0x1600000 else m[0],s); r.append(s)
    return r
A,B=dis(rb,ad),dis(body,ad); print(hit[0],'retail',sz,'mine',len(body))
for l in list(difflib.unified_diff(A,B,'retail','mine',lineterm='',n=2))[2:2+N]: print(l)
