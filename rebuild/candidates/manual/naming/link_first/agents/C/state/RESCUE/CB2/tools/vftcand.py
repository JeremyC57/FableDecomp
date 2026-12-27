"""vftcand.py : for every class type descriptor of Fable.exe the class tables that vtgate2._retail_vft finds, now and with one more condition (slot 0 is an address in .text). Prints each class whose list changes. Reads Fable.exe only."""
import os,re,struct
E=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',E,60)[0]; k=struct.unpack_from('<H',E,pe+6)[0]; o=pe+24+struct.unpack_from('<H',E,pe+20)[0]
SS=[(E[o+40*i:o+40*i+8].rstrip(b'\0').decode(),)+struct.unpack_from('<IIII',E,o+40*i+8) for i in range(k)]
def va(p):
    for n,vs,v,rs,rp in SS:
        if rp<=p<rp+rs: return 0x400000+v+p-rp
    return 0
T=[(0x400000+v,0x400000+v+vs) for n,vs,v,rs,rp in SS if n=='.text'][0]
# every aligned dword value of the file -> its places (only values that can be an address)
D={}
n=len(E)//4
for i,v in enumerate(struct.unpack('<%dI'%n,E[:4*n])):
    if 0x122d000<=v<0x1500000: D.setdefault(v,[]).append(4*i)
ch=nc=one=0
for m in re.finditer(rb'\.\?A[VU][ -~]+?\0',E):
    td=va(m.start())-8; a=[]
    for q in D.get(td,()):
        if q>=12 and struct.unpack_from('<II',E,q-12)==(0,0):
            for c in D.get(va(q-12),()):
                if va(c)%4==0 and not T[0]<=va(c)<T[1]: a.append((va(c)+4,struct.unpack_from('<I',E,c+4)[0]))
    if not a: continue
    nc+=1; b=[x for x in a if T[0]<=x[1]<T[1]]
    if len(b)==1: one+=1
    if a!=b: ch+=1; print(m.group()[4:-1].decode()[:70],'now',['%08x'%x[0] for x in a],'with the condition',['%08x'%x[0] for x in b])
print('classes with a table at offset 0:',nc,'lists that change:',ch,'classes with exactly one table then:',one)
