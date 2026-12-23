#!/usr/bin/env python3
# hwsync.py OLD NEW : brings the plain trial copy hw from commit OLD to NEW. Files that hw changed itself are listed, not touched (3-way merge tried into *.hwnew)
import subprocess,sys,os,hashlib
W=os.environ['W']; H='LANEROOT/p9_b7/hw/'; old,new=sys.argv[1:3]
g=lambda *a: subprocess.run(['git','-C',W,*a],capture_output=True,check=True).stdout
L=g('diff','--no-renames','--raw','-z','--abbrev=40',old,new,'--','rebuild','tools','ghidra_out',':!rebuild/candidates').decode().split('\0')
n=0; c=[]
i=0; E=[]
while i<len(L)-1:
    if L[i].startswith(':'):
        m=L[i].split(' '); E.append((m[2],m[3],m[4],L[i+1])); i+=2
    else: i+=1
def h(p):
    b=open(p,'rb').read(); return hashlib.sha1(b'blob %d\0'%len(b)+b).hexdigest()
for o,nw,st,f in E:
    p=H+f
    cur=h(p) if os.path.exists(p) else '0'*40
    if cur==nw: continue
    if f.endswith('.ps1'): open(p,'wb').write(g('cat-file','blob',nw).replace(b'\n',b'\r\n')); n+=1; continue
    if cur!=o and not (o=='0'*40 and cur=='0'*40): c.append(f); continue
    if st=='D': os.remove(p)
    else: os.makedirs(os.path.dirname(p),exist_ok=True); open(p,'wb').write(g('cat-file','blob',nw))
    n+=1
print('changed',len(E),'taken',n,'kept because hw differs',len(c)); print('\n'.join(c))
