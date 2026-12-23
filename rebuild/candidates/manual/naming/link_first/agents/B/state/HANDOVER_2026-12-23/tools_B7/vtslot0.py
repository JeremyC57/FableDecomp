# vtslot0.py ROW.. : class tables that the retail function stores (mov dword [reg],imm) with slot 0 and its first bytes
import sys,struct,re
d=open('/opt/fable_retail/Fable.exe','rb').read(); pe=struct.unpack_from('<I',d,0x3c)[0]; ns=struct.unpack_from('<H',d,pe+6)[0]; oh=struct.unpack_from('<H',d,pe+20)[0]
S=[struct.unpack_from('<IIII',d,pe+24+oh+40*i+8) for i in range(ns)]
def rd(v,n):
    for vs,va,rs,rp in S:
        if va<=v-0x400000<va+max(vs,rs): o=rp+v-0x400000-va; return d[o:o+n]
for a in sys.argv[1:]:
    x=int(a,16); c=rd(x,600); e=c.find(b'\xcc\xcc'); c=c[:e if e>0 else 600]
    for m in re.finditer(rb'\xc7[\x00-\x07\x40-\x47\x80-\x87]',c):
        for o in (2,3,6):
            v=struct.unpack_from('<I',c.ljust(700,b'\0'),m.start()+o)[0]
            if 0x1229000<=v<0x1370000:
                s=struct.unpack('<I',rd(v,4))[0]
                if 0x401000<=s<0x1229000: print(a,'table %08X slot0 %08X'%(v,s),rd(s,32).hex()); break
