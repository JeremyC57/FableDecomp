"""headl.py: writes the Retail: and Name: lines after the Leaf: line (again): length from own.py, ret from Fable.exe's bytes (printed by t/disa.py), PDB files from t/rawname.py"""
import os,re,subprocess
L=os.environ['L']; D=L+'/v12/he/'; N={}
for l in open(L+'/pm/own_he.out'):
    m=re.match(r"(\w{8}) \('EQUAL', (\d+)\) \[\] (\S+)",l); assert m,l; N[m[1]]=int(m[2])
P={}
for l in open(L+'/pm/rawname_he.out'):
    m=re.match(r'(?:ok |DIFF) (\w{8}) raw: (.*?) \|',l)
    if m: P[m[1]]=re.findall(r'Ego_r|FableWin|Ego_d',m[2])
P['00789d90']=['Ego_r','FableWin','Ego_d']; W=os.environ['S']+'/wt_coord'
for a in open(D+'all.lst').read().split():
    p=D+'src/%s.cpp'%a; t=open(p).read(); s=re.search(r'^// Leaf: *(\S+)',t,re.M)[1]
    t=re.sub(r'(?m)^// (Retail|Name): .*\n','',t)
    o=subprocess.run(['python3',L+'/t/disa.py',a,str(N[a])],capture_output=True,text=True,cwd=W,env=dict(os.environ,W=W)).stdout
    r=sorted(set(re.findall(r'\bret\b *(\w*)',o))); j=o.strip().split('\n')[-1]
    e='`ret %d`'%int(r[0],0) if r and r[0] else 'plain `ret`' if r else '`jmp` at the end'
    c='__fastcall' if ('@@YI' in s or '@@SI' in s or s.endswith('BuildUpTime@')) else 'thiscall'
    h=[x+'.pdb' for x in P[a]]; assert h,(a,s)
    n=', '.join(h[:-1])+' and '+h[-1]
    if a=='00789d90': n+=' (in an anonymous namespace)'
    if a=='007475c0': n+='. The only caller is CTCStealth::UpdateHearability 0x007479B0, and CTCStealth::GetVisibilityMultiplier 0x00747660 follows; no PDB file has a class CTCHearabilityManager'
    b='// Retail: Fable.exe (TLC, VC7.1) @ 0x%s, %d bytes, %s, %s.\n// Name: %s.\n'%(a.upper(),N[a],c,e,n)
    t=re.sub(r'(?m)^(// Leaf: .*\n)',lambda m:m[1]+b,t,count=1); open(p,'w').write(t)
