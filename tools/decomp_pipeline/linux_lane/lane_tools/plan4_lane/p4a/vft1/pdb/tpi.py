import struct,sys,re
def numleaf(d,o):
    v=struct.unpack_from("<H",d,o)[0]
    if v<0x8000: return v,o+2
    sz={0x8000:1,0x8001:2,0x8002:2,0x8003:4,0x8004:4,0x8009:8,0x800a:8}[v]
    return None,o+2+sz
def cstr(d,o):
    e=d.index(b"\0",o); return d[o:e].decode("latin1"),e+1
def classes(path):
    d=open(path,"rb").read()
    hs=struct.unpack_from("<I",d,4)[0]; ti=struct.unpack_from("<I",d,8)[0]
    o=hs; res=[]
    while o<len(d)-4:
        ln,k=struct.unpack_from("<HH",d,o)
        if k in (0x1504,0x1505,0x1506):
            cnt,prop,fl=struct.unpack_from("<HHI",d,o+4)
            p=o+4+ (16 if k!=0x1506 else 8)
            sz,p=numleaf(d,p); nm,p=cstr(d,p); un=""
            if prop&0x200: un,p=cstr(d,p)
            res.append((ti,k,prop,cnt,nm,un,fl))
        o+=ln+2; ti+=1
    return res
if __name__=="__main__":
    pat=re.compile(sys.argv[2])
    for r in classes(sys.argv[1]):
        if pat.search(r[4]) or pat.search(r[5]): print("%x\t%x\tprop=%x\tcnt=%d\t%s\t%s"%(r[0],r[1],r[2],r[3],r[4],r[5]))
