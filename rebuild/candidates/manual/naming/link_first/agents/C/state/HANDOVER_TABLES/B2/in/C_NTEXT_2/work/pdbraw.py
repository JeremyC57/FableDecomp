"""pdbraw.py KIT LANE: exact search of every own name of the kit (names.tsv) and every symbol of DESCRIPTIVE.tsv in the three PDB files, in the raw file and in its streams put together from their pages"""
import sys,struct,re
S='SCRATCH/'; L=S+'lanes/CD2/'; K,A=sys.argv[1:3]
def streams(b):
    ps,_,_,ds,_,mp=struct.unpack_from('<6I',b,32); pg=lambda k:b[k*ps:k*ps+ps]; n=lambda x:(x+ps-1)//ps
    q=struct.unpack_from('<%dI'%n(ds),b,mp*ps); D=b''.join(pg(k) for k in q)[:ds]; c=struct.unpack_from('<I',D)[0]; z=struct.unpack_from('<%dI'%c,D,4); o=4+4*c
    for s in z:
        s=0 if s==0xffffffff else s; p=struct.unpack_from('<%dI'%n(s),D,o); o+=4*n(s); yield b''.join(pg(k) for k in p)[:s]
Q={}
for l in open(L+A+'/names.tsv'): r,n=l.rstrip('\n').split('\t')[:2]; Q.setdefault(n,[r,'own'])
for l in open(L+f'in/{K}/DESCRIPTIVE.tsv').read().split('\n')[1:]:
    q=l.split('\t')
    if len(q)>2 and q[0]!='delete': Q[q[2]]=[q[1],'DESCRIPTIVE']
X=sys.argv[3:]
H={n:[] for n in Q}; W={x:[] for x in X}
for p in('Ego_r','FableWin','Ego_d'):
    b=open(S+'pdb/debug tlc/'+p+'.pdb','rb').read(); assert b[:28]==b'Microsoft C/C++ MSF 7.00\r\n\x1aD',b[:32]
    T=[b]+[s for s in streams(b) if len(s)>1000]; tok=set()
    for t in T: tok.update(re.findall(rb'[?_][A-Za-z0-9_@?$]{4,}',t))
    for n in Q:
        if n.encode() in tok: H[n].append(p)
    for x in X: W[x].append(p+':%d'%sum(t.count(x.encode()) for t in T[1:]))
for n,(r,k) in sorted(Q.items(),key=lambda z:z[1]): print(r,k,'+'.join(H[n]) or 'none',n[:150],sep='\t')
for x in X: print('word',x,*W[x],sep='\t')
