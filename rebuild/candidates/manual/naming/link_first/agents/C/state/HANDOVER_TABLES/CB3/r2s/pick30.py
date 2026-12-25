import os,re
S='/tmp/claude-0/s/912842151751/scratchpad'; L=S+'/lanes/CB3'
kit=set(open(L+'/nv/ct2.rows').read().split())
for k in os.listdir(L+'/in'):
    p=L+'/in/%s/rows.txt'%k
    if os.path.exists(p): kit|=set(open(p).read().split())
T=[]
for l in open(S+'/research/sweep/GROUPS2.tsv').read().split('\n')[1:]:
    f=l.split('\t')
    if len(f)>9 and f[0]=='1' and f[1]=='CB3' and f[2]=='CTC': T.append((f[5],f[6],f[7],f[9].split(',')))
free=[t for t in T if not set(t[3])&kit]; print(len(T),'tables',len(free),'without a row in a kit')
st=len(free)/30; P=[free[int(i*st)] for i in range(30)]
open(L+'/r2s/t30.tsv','w').write(''.join('\t'.join([a,n,k,','.join(r)])+'\n' for a,n,k,r in P)); print(len({r for p in P for r in p[3]}),'rows'); [print(p[0],p[1],p[2],len(p[3])) for p in P]
