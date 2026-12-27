"""mkcases.py: changed copies of 00804020's objects for the failing cases. a: one byte of a relocation-free place in the body of one NEQ copy with an anonymous name, in the NEW object; a2: the same in a NOADDR copy (the predicate);
b: the same NEQ copy's name in HEAD's object gets one other letter (HEAD does not have the copy); b2: the same for the predicate; c: one of the hashes in the NEW object's string table changed; c2: in HEAD's"""
import os,struct,shutil,sys
P=os.environ['L']+'/gp5';X=os.environ['L']+'/s56_C_CTCLIST_1';a='00804020'
new=open(f'{X}/lv/00/80/{a}/{a}.obj','rb').read();head=open(f'{X}/own_head/{a}.obj','rb').read()
def syms(d):
    _,nsec,_,symp,n,opt,_=struct.unpack_from('<HHIIIHH',d,0);st=symp+n*18;i=0
    while i<n:
        o=symp+i*18
        if d[o:o+4]==b'\0\0\0\0':
            f=st+struct.unpack_from('<I',d,o+4)[0];yield d[f:d.index(b'\0',f)].decode('latin1'),f,struct.unpack_from('<h',d,o+12)[0],struct.unpack_from('<I',d,o+8)[0],d[o+16],20+opt
        i+=1+d[o+17]
def body(d,start):
    for n,f,sec,val,cls,sh in syms(d):
        if n.startswith(start) and '?A0x' in n and sec>0 and cls==2:
            s=struct.unpack_from('<8sIIIIIIHHI',d,sh+(sec-1)*40);rel={struct.unpack_from('<I',d,s[5]+10*k)[0]+j for k in range(s[7]) for j in range(4)}
            return n,f,s[4],s[3],rel
def byte(d,start):
    n,f,ptr,size,rel=body(d,start);k=next(k for k in range(size-1,0,-1) if k not in rel);b=bytearray(d);b[ptr+k]^=1;print(' byte',hex(k),'of',size,'in',n[:110]);return bytes(b)
def name(d,start,old,neu):
    n,f,*_=body(d,start);k=f+n.index(old);b=bytearray(d);b[k:k+len(old)]=neu.encode();print(' name',n[:110],'->',neu);return bytes(b)
def hsh(d,start):
    n,f,*_=body(d,start);k=f+n.index('?A0x')+4;b=bytearray(d);b[k:k+8]=b'01234567';print(' hash in',n[:110]);return bytes(b)
F='??$__find_if@PAVCTargetPoint@NPlayerTargeting@@VCTargetPointIsNotEnemyOfThing';Q='??RCTargetPointFilter_FurtherFromPosThan@'
for c,(n,h) in {'a':(lambda:byte(new,F),None),'a2':(lambda:byte(new,Q),None),'b':(None,lambda:name(head,F,'IsNotEnemy','IsNotEnemX')),'b2':(None,lambda:name(head,Q,'FurtherFrom','FurtherFroX')),'c':(lambda:hsh(new,Q),None),'c2':(None,lambda:hsh(head,Q))}.items():
    print(c); D=f'{P}/case_{c}'; os.makedirs(f'{D}/lv/00/80/{a}',exist_ok=True); os.makedirs(D+'/oh',exist_ok=True)
    open(f'{D}/lv/00/80/{a}/{a}.obj','wb').write(n() if n else new); open(f'{D}/oh/{a}.obj','wb').write(h() if h else head)
