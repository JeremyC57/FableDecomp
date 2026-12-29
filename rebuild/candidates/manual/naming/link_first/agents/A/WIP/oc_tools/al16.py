"""al16.py OBJDIR EXE : landed objects whose own function has section alignment 16 although its address is no multiple of 16"""
import sys,os,struct,glob,re,collections
from multiprocessing import Pool
R=(sys.argv+[""])[1]
def one(a):
    p='%s/%s.obj'%(R,a)
    if not os.path.exists(p): return None
    d=open(p,'rb').read(); ns=struct.unpack_from('<H',d,2)[0]; ps,n=struct.unpack_from('<II',d,8); st=ps+18*n
    leaf=LEAF.get(a); i=0
    while i<n:
        o=ps+18*i; v,sc,ty,cl,na=struct.unpack_from('<IhHBB',d,o+8); b=d[o:o+8]
        if sc>0 and cl==2:
            nm=(d[st+struct.unpack('<I',b[4:])[0]:].split(b'\0',1)[0] if b[:4]==b'\0'*4 else b.rstrip(b'\0')).decode('latin1')
            if nm==leaf: ch=struct.unpack_from('<I',d,20+40*(sc-1)+36)[0]; return a,1<<(((ch>>20)&15)-1) if (ch>>20)&15 else 0,v
        i+=1+na
    return a,None,0
LEAF={}
for l in open('rebuild/oracles/self_symbols.tsv',encoding='utf-8',errors='replace'):
    q=l.split('\t'); LEAF.setdefault(q[0].lower(),q[1])
for f in glob.glob('rebuild/src/compiled/*/*/*.cpp'):
    a=f[-12:-4]
    if a not in LEAF:
        m=re.search(r'^// ?Leaf:\s*(\S+)',open(f,encoding='utf-8',errors='replace').read(),re.M)
        if m: LEAF[a]=m[1]
if __name__=='__main__':
    c=collections.Counter(); out=[]
    with Pool(3) as p:
        for r in p.imap_unordered(one,sorted(LEAF),chunksize=300):
            if r is None: c['no object (thin or library)']+=1; continue
            a,al,v=r; s=int(a,16)%16
            c[(al,'on 16' if s==0 else 'not on 16')]+=1
            if al==16 and s: out.append(a)
    print(c); open(sys.argv[3],'w').write('\n'.join(sorted(out))+'\n')
