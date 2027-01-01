"""oldall.py KIT OUT : every landed object (full set lp5, or today's object where one was compiled) that mentions, defined or not, used or not, a spelling of an address of KIT that is not the chosen one.
Finds the unused helper copies that a search over the references of Fable.exe cannot see."""
import sys,os,re,struct,csv,collections
from multiprocessing import Pool
S=os.environ['S']; W=S+'/lanes/ED2/snap/'; N=S+'/lanes/ED2/n1/'; K=sys.argv[1]; H=re.compile(r'\?A0x[0-9a-f]{8}'); A=lambda s:H.sub('?A0x',s)
cho={}
for r in csv.reader(open(S+'/keep/ED6/TABLE.tsv'),delimiter='\t',quoting=3):
    if len(r)>9 and re.fullmatch('[0-9a-f]{8}',r[0]) and r[2]==K: cho[r[0]]=r[4]
for l in open(N+'choice.tsv'):
    q=l.rstrip('\n').split('\t')
    if q[0] in cho and len(q)>1: cho[q[0]]=q[1]
for f in ('need12.tsv','need12b.tsv'):
    for l in open(S+'/keep/ED6/'+f):
        q=l.rstrip('\n').split('\t')
        if q[1] in cho: cho[q[1]]=q[3]
nm=collections.defaultdict(set)      # name -> addresses
for f,ai,si in (('reloc_bindings.tsv',1,0),('self_symbols.tsv',0,1)):
    for l in open(W+'rebuild/oracles/'+f,encoding='latin1'):
        q=l.rstrip('\n').split('\t')
        if len(q)>max(ai,si): nm[A(q[si])].add(q[ai].lower())
for l in open(S+'/keep/ED6/need12.tsv'): q=l.rstrip('\n').split('\t'); nm[A(q[2])].add(q[1])
good={A(v) for v in cho.values()}
old={n:sorted(a&set(cho)) for n,a in nm.items() if a&set(cho) and n not in good}
two={n for n in old if nm[n]-set(cho)}      # also a name of another address: listed with a mark
def names(p):
    try: b=open(p,'rb').read()
    except OSError: return []
    if len(b)<20: return []
    ps,ns=struct.unpack_from('<II',b,8); st=ps+18*ns; i=0; o=[]
    while i<ns:
        r=ps+18*i; n=b[r:r+8]; n=n.rstrip(b'\0') if n[:4]!=b'\0\0\0\0' else b[st+struct.unpack_from('<I',n,4)[0]:].split(b'\0',1)[0]
        n=A(n.decode('latin1'))
        if n in old: v,s,t,c,a=struct.unpack_from('<IhHBB',b,r+8); o.append((n,'defined' if s else 'undefined'))
        i+=1+b[r+17]
    return o
def one(a):
    for d in ('w/cur12/hd/obj','w/cur/hd/obj'):
        p=N+d+'/%s.obj'%a
        if os.path.exists(p): return a,d.split('/')[1],names(p)
    return a,'full',names(S+'/lanes/LK2/lp5/obj/%s.obj'%a)
if __name__=='__main__':
    R=sorted(f[:8] for f in os.listdir(S+'/lanes/LK2/lp5/obj') if f.endswith('.obj')); n=0; rows=set()
    with Pool(2) as p, open(sys.argv[2],'w') as o:
        for a,w,l in p.imap_unordered(one,R,200):
            for x,d in sorted(set(l)):
                for ad in old[x]: n+=1; rows.add(a); o.write('\t'.join((a,ad,x,cho[ad],d,w,'also at '+' '.join(sorted(nm[x]-set(cho))) if x in two else '-'))+'\n')
    print(len(R),'objects;',len(old),'old spellings of',len(cho),'addresses;',n,'lines in',len(rows),'rows')
