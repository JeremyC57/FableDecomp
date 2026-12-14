import struct,sys
def load(p):
    pe=open(p,'rb').read(); l=struct.unpack_from('<I',pe,0x3c)[0]; n=struct.unpack_from('<H',pe,l+6)[0]; osz=struct.unpack_from('<H',pe,l+20)[0]
    ib=struct.unpack_from('<I',pe,l+24+28)[0]; secs=[]
    for i in range(n):
        o=l+24+osz+40*i; vs,va,rs,rp=struct.unpack_from('<IIII',pe,o+8); secs.append((va,max(vs,rs),rp,rs))
    return pe,ib,secs
def cut(img,addr,n):
    pe,ib,secs=img; rva=addr-ib
    for va,sz,rp,rs in secs:
        if va<=rva<va+sz: return pe[rp+rva-va:rp+rva-va+n]
    raise ValueError(hex(addr))
if __name__=='__main__':
    img=load(sys.argv[1]); a=int(sys.argv[2],16); n=int(sys.argv[3]); sys.stdout.buffer.write(cut(img,a,n))
