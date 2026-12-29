import os,struct,re,glob,sys,multiprocessing as mp
S=os.environ['S']; have=set(open(S+'/tabsweep3/tabrows.txt').read().split())
def one(p):
    a=re.search(r'([0-9a-f]{8})\.obj$',p)
    if not a or a[1] in have: return None
    b=open(p,'rb').read()
    if b'??_7' not in b: return None
    n=struct.unpack_from('<H',b,2)[0]; sp,ns=struct.unpack_from('<II',b,8); st=sp+18*ns; i=0
    while i<ns:
        q=b[sp+18*i:sp+18*i+8]; val,sec,ty,sc,aux=struct.unpack_from('<IhHBB',b,sp+18*i+8); i+=1+aux
        if q[:4]==b'\0\0\0\0':
            x=st+struct.unpack('<I',q[4:])[0]
            if b[x:x+4]==b'??_7' and sec>0: return a[1]
    return None
L=glob.glob(S+'/lanes/LK2/lp4/obj/**/*.obj',recursive=True)
with mp.Pool(4) as P: R=[x for x in P.imap_unordered(one,L,200) if x]
print('objects',len(L),'table objects not in tabrows',len(R),sorted(R)[:20])
