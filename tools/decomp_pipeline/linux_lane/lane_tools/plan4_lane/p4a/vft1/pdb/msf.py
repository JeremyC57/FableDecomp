import struct,sys
def streams(path):
    f=open(path,"rb"); sb=f.read(56)
    bs,fpm,nb,dsz,_,bma=struct.unpack("<IIIIII",sb[32:56])
    ndb=(dsz+bs-1)//bs
    nmap=(ndb*4+bs-1)//bs
    f.seek(bma*bs); idx=struct.unpack("<%dI"%ndb, f.read(ndb*4))
    d=b"".join((f.seek(i*bs),f.read(bs))[1] for i in idx)[:dsz]
    ns=struct.unpack("<I",d[:4])[0]
    sz=struct.unpack("<%dI"%ns,d[4:4+4*ns]); off=4+4*ns
    out=[]
    for s in sz:
        if s==0xffffffff: s=0
        n=(s+bs-1)//bs; bl=struct.unpack("<%dI"%n,d[off:off+4*n]); off+=4*n
        out.append((s,bl))
    def read(k):
        s,bl=out[k]; return b"".join((f.seek(i*bs),f.read(bs))[1] for i in bl)[:s]
    return ns,out,read
if __name__=="__main__":
    ns,out,read=streams(sys.argv[1]); print(ns,[o[0] for o in out[:6]])
    open(sys.argv[2],"wb").write(read(2))
