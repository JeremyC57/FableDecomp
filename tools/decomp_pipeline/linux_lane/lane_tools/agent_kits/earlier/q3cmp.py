# q3cmp.py <label> <obj>...: per ??_GCActionParam*@NUISystem copy: size, form, == retail at the spelling's address (/Os, masked relocations),
# == retail 0x0054A480 (CActionParamFloat's /O2 ??_G, the only /O2 body of this family in retail), masked relocations.
import sys,os,struct
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__))); import coffeq
d=open(os.environ["FABLE_EXE"],'rb').read()
pe=struct.unpack_from('<I',d,0x3c)[0]; ns=struct.unpack_from('<H',d,pe+6)[0]; opt=struct.unpack_from('<H',d,pe+20)[0]
def rd(va,n):
    for k in range(ns):
        so=pe+24+opt+k*40; vs,sva,rs,rp=struct.unpack_from('<IIII',d,so+8)
        if 0x400000+sva<=va<0x400000+sva+rs: o=rp+va-0x400000-sva; return d[o:o+n]
A={"??_GCActionParam@NUISystem@@UAEPAXI@Z":0x0041c88f,"??_GCActionParamULONG@NUISystem@@UAEPAXI@Z":0x0041c8c5,"??_GCActionParamState@NUISystem@@UAEPAXI@Z":0x0047ce87,"??_GCActionParamSLONG@NUISystem@@UAEPAXI@Z":0x0047cebd}
def mask(b,rels):
    b=bytearray(b)
    for (o,s,t) in rels: b[o:o+4]=b'\0\0\0\0'
    return bytes(b)
def rmask(b,offs):
    b=bytearray(b)
    for o in offs: b[o:o+4]=b'\0\0\0\0'
    return bytes(b)
lab=sys.argv[1]
for ob in sys.argv[2:]:
    secs,_=coffeq.parse(ob)
    for s,va in A.items():
        if s not in secs: continue
        fl,al,data,rels=secs[s]; m=mask(data,rels); offs=[r[0] for r in rels]
        os_=rmask(rd(va,len(data)),offs)==m and len(data)==29
        o2=rmask(rd(0x0054a480,len(data)),offs)==m
        form="Os-inline(29,pop ecx)" if len(data)==29 and data[-7]==0x59 else ("O2-inline(add esp,4)" if b'\x83\xc4\x04' in data and not any('??1' in str(r[1]) for r in rels) else ("outofline-dtor" if any('??1' in str(r[1]) for r in rels) else ("framepointer" if data[:3]==b'\x55\x8b\xec' else "other")))
        print(lab,os.path.basename(os.path.dirname(ob)) or ob,s.split('@')[0][4:],len(data),form,"EQ@%08x"%va if os_ else "NEQ@%08x"%va,"==0054a480" if o2 else "!=0054a480",sep="\t")
