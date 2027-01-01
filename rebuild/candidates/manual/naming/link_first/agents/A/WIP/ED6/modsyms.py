"""modsyms.py PDB OBJREGEX : data and constant records (S_LDATA32, S_GDATA32, S_CONSTANT, old and new kinds) in the module's own symbol stream; a record inside a procedure is marked"""
import sys,struct,re
src=open(__import__('os').environ['S']+'/pdb_module.py').read(); A=sys.argv[:]; exec(src[:src.index('p=64; mods=[]')])
p=64; rx=re.compile(A[2],re.I); n=0
while p<64+mi:
    q=p+64; sn=struct.unpack_from('<H',D,p+34)[0]; cb=struct.unpack_from('<I',D,p+36)[0]; e=D.index(b'\0',q); a=D[q:e].decode('latin1'); e2=D.index(b'\0',e+1); p=(e2+1+3)&~3
    if not rx.search(a): continue
    n+=1; print('==',a,'stream',sn,'symbol bytes',cb)
    if sn==0xffff: continue
    B=rd(sn)[:cb]; o=4; depth=0
    while o+4<=len(B):
        l,k=struct.unpack_from('<HH',B,o)
        if l<2: break
        b=B[o+4:o+2+l]
        if k in(0x100a,0x100b,0x110f,0x1110): depth+=1
        elif k==0x0006: depth-=1
        elif k in(0x1007,0x1008,0x110c,0x110d): 
            t,of,sg=struct.unpack_from('<IIH',b); nm=b[10:]; nm=nm[1:1+nm[0]] if k<0x1100 else nm.split(b'\0')[0]; print('  ','data ','L' if k in(0x1007,0x110c) else 'G','%d:%08x type %x'%(sg,of,t),nm.decode('latin1'),'(in a procedure)' if depth>0 else '(file scope)')
        elif k in(0x1002,0x1107): print('  ','const',b[4:60])
        o+=2+l
print(n,'modules')
