"""fixname.py FOLDER: `// Name:` lines that name fewer PDB files than the raw bytes show (t/rawname.py output in pm/rawname_FOLDER.out), or that give an ??_E form though the ??_G name is there, get the measured list. Lines that already name Ego_r.pdb and FableWin.pdb stay."""
import os,re,sys
L=os.environ['L']; F=sys.argv[1]; D=L+'/v12/'+F+'/src/'; n=0
def lst(h): h=[x+'.pdb' for x in h]; return h[0] if len(h)==1 else ', '.join(h[:-1])+' and '+h[-1]
for l in open(L+'/pm/rawname_%s.out'%F):
    m=re.match(r'(?:ok |DIFF) (\w{8}) raw: (.*?) \|',l)
    if not m: continue
    h=re.findall(r'Ego_r|FableWin|Ego_d',m[2]); p=D+m[1]+'.cpp'; t=open(p,encoding='latin-1',newline='').read(); o=t
    if not h: continue
    t=re.sub(r'(?m)^// Name: FableWin\.pdb \((?:the name list of one PDB|one PDB)\)',lambda _:'// Name: '+lst(h),t)
    t=re.sub(r'(?m)^// Name: (?:Ego_d|FableWin)\.pdb \([^)\n]*have? ?s? the \?\?_E form of the same function\)|^// Name: (?:Ego_d|FableWin)\.pdb \([^)\n]*has the \?\?_E form of the same function\)',lambda _:'// Name: '+lst(h),t)
    t=re.sub(r'(?m)^// Name: FableWin\.pdb and Ego_d\.pdb\.',lambda _:'// Name: '+lst(h)+'.',t)
    if h==['FableWin','Ego_d']:
        t=t.replace('; FableWin.pdb has the name too.','; FableWin.pdb and Ego_d.pdb have the name too.'); t=re.sub(r'(?m)^(// Identity.*?; )FableWin\.pdb (\?\?0)',r'\1FableWin.pdb and Ego_d.pdb \2',t)
    if t!=o:
        open(p,'w',encoding='latin-1',newline='').write(t); n+=1
        for x,y in zip(o.split('\n'),t.split('\n')):
            if x!=y: print(m[1],x[:90],'=>',y[:110]); assert x.startswith('//') and y.startswith('//')
print('files',n)
