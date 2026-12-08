# vstores.py <tri.tsv>: per class, the .text sites storing its vftable (mov [reg],imm32) and whether a call to 0x008B0AB0 precedes within 40 bytes
import sys,os,struct
E=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',E,0x3c)[0]; ns=struct.unpack_from('<H',E,pe+6)[0]; so=pe+24+struct.unpack_from('<H',E,pe+20)[0]
for i in range(ns):
    n=E[so+40*i:so+40*i+8].rstrip(b'\0'); vs,va,rs,rp=struct.unpack_from('<IIII',E,so+40*i+8)
    if n==b'.text': T=(va+0x400000,rp,rs)
for l in open(sys.argv[1]):
    q=l.rstrip('\n').split('\t'); vf=int(q[2],16); pat=struct.pack('<I',vf); out=[]
    p=T[1]
    while True:
        j=E.find(pat,p,T[1]+T[2])
        if j<0: break
        if E[j-2]==0xC7: 
            va=T[0]+(j-2-T[1]); w=E[j-2-40:j-2]; called=False
            for k in range(len(w)-4):
                if w[k]==0xE8:
                    tgt=T[0]+(j-2-40+k-T[1])+5+struct.unpack_from('<i',w,k+1)[0]
                    if tgt==0x008B0AB0: called=True
            out.append('%08x%s'%(va,'*' if called else ''))
        p=j+1
    print(q[0],q[1],' '.join(out))
