# comdat.py <obj> <symbol>: section number, COMDAT selection of the section that defines <symbol> (COFF aux record of the section symbol)
import sys,struct
d=open(sys.argv[1],"rb").read(); sym=sys.argv[2]
ns=struct.unpack_from("<H",d,2)[0]; pst,nsy=struct.unpack_from("<II",d,8)
strt=pst+18*nsy
def name(o):
    r=d[o:o+8]
    if r[:4]==b"\0\0\0\0": off=struct.unpack_from("<I",r,4)[0]; e=d.index(b"\0",strt+off); return d[strt+off:e].decode()
    return r.rstrip(b"\0").decode()
secsel={}; i=0; target=None
while i<nsy:
    o=pst+18*i; n=name(o); val,sec,typ,scl,naux=struct.unpack_from("<IhHBB",d,o+8)
    if scl==3 and naux==1 and val==0:
        a=o+18; length,nrel,nln,chk,num,sel=struct.unpack_from("<IHHIHB",d,a); secsel[sec]=(sel,length)
    if n==sym: target=sec
    i+=1+naux
SEL={1:"NODUPLICATES",2:"ANY",3:"SAME_SIZE",4:"EXACT_MATCH",5:"ASSOCIATIVE",6:"LARGEST"}
print(sys.argv[1].split("/")[-1], sym, "section",target, "selection", SEL.get(secsel.get(target,(0,0))[0],secsel.get(target)), "length", secsel.get(target,(0,0))[1])
