import os,re,glob,sys
S=os.environ['S']; exec(open(S+'/research/pe2/pushstr.py').read().split('\nfor a in')[0])
K=sys.argv[1]; code=lambda x:0x401000<=x<0x1229000
R=open(S+'/codex_review/kits/%s/README.md'%K).read(); T=re.findall(r'^\| (0x01[0-9A-F]{6}) \| (\S+) \| (\d+) \|',R,re.M); bad=0; W={}
for t,c,n in T:
    n=int(n); w=struct.unpack('<%dI'%(n+1),rd(int(t,16),4*n+4)); W[c]=w
    if not all(map(code,w[:n])) or code(w[n]): bad+=1; print('LEN',t,c,n,hex(w[n]))
nn=0; none=set()
for h in glob.glob(S+'/codex_review/kits/%s/stage/rebuild/include/engine/*.h'%K):
    c=os.path.basename(h)[:-2]
    for i,a in re.findall(r'// slot +(\d+) +(0x[0-9A-F]{8})',open(h).read()):
        if c not in W: none.add(c); continue
        nn+=1
        if int(i)>=len(W[c])-1 or W[c][int(i)]!=int(a,16): bad+=1; print('SLOT',c,i,a,hex(W[c][int(i)]) if int(i)<len(W[c]) else '-')
print('tables',len(T),'slot comments',nn,'bad',bad,'headers without a table in the README',sorted(none))
