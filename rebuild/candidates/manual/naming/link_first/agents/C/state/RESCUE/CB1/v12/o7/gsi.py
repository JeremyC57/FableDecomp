import os,sys,re,subprocess
L=os.environ['L']+'/'; sys.path[:0]=[L+'v12/tb',L+'t']; import slotn as N
Z=N.Z
by={}
for k,v in Z.cls.items():
    if 0 in v: by[re.sub(r'^\.\?A[VU]','',k)]=v[0]
e=Z.slots(by['CGameScriptInterface@@']); print(len(e),'%08x'%by['CGameScriptInterface@@'])
V={}
for l in open(os.environ['S']+'/cb1tmp/gsib.txt'):
    m=re.match(r'\s+(\w+)\s+pureintro (\d+) (.*)',l)
    if m: V[int(m[2])]=m[3].strip()
nm=[N.leaf('%08x'%x) or '-' for x in e]
u=subprocess.run(['llvm-undname'],input='\n'.join(x if x!='-' else '?none@@YAXXZ' for x in nm)+'\n',capture_output=True,text=True).stdout
D=[b.split('\n')[1] if '\n' in b else b for b in u.strip().split('\n\n')]
print(len(D),len(nm))
def norm(s):
    s=re.sub(r'\b(class|struct|enum|public:|protected:|private:|virtual|__thiscall|__cdecl)\b\s*','',s).replace('public: ','').replace('protected: ','').replace('private: ','')
    s=s.replace('CGameScriptInterface::','',1); s=s.replace(' ',''); s=s.replace('(void)','()'); return s
bad=0
for i in range(1,len(e)):
    if nm[i]=='-': print(i,'%08x'%e[i],'NO NAME',V.get(i)); continue
    if norm(D[i])!=norm(V.get(i,'?')):
        bad+=1; print(i,'%08x'%e[i],nm[i][:150],'| PDB:',V.get(i))
print('differ',bad)

W=[i for i in range(1,len(e)) if nm[i]!='-']
print('=== sites')
for i in range(1,len(e)):
    f=re.match(r'\?(\w+)@(.*?)@@',nm[i]); w=re.match(r'.*?(\w+)\(',V.get(i,'')); 
    if not f or not w or f[1]!=w[1] or f[2]!='CGameScriptInterface': print('N',i,'%08x'%e[i],nm[i],'| PDB:',V.get(i))
open(os.environ['S']+'/cb1tmp/gsi_names.txt','w').write('\n'.join('%d %08x %s'%(i,e[i],nm[i]) for i in W))
