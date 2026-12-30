"""fin.py: head comments of v/: the PDBs that hold the name (nm.tsv), the measured size (v1.log); --check: only lists"""
import re,glob
nm={l.split('\t')[0]:l.split('\t')[1] for l in open('nm.tsv')}
sz={}; r=None
for l in open('v1.log',encoding='latin1'):
    if l.startswith('#### '): r=l.split()[1]
    m=re.search(r'size (\d+) of (\d+)',l)
    if m and r: sz[r]=m[1]
say={'Ego_r FableWin Ego_d':'all three PDBs','FableWin Ego_d':'FableWin.pdb and Ego_d.pdb','NONE':'no PDB lists this instance; the STLport 4.6 name on the proven types'}
for f in sorted(glob.glob('v/*.cpp')):
    r=f[2:10]; t=o=open(f,encoding='latin1').read()
    t,n=re.subn(r'^// Name: (Ego_r\.pdb and FableWin\.pdb|all three PDBs|FableWin\.pdb and Ego_d\.pdb|no PDB (?:name set )?lists this instance; the STLport 4\.6 name on the proven types)',lambda m:'// Name: '+say[nm[r]],t,1,re.M)
    if not n: print(r,'no Name line',nm[r])
    if r in sz:
        t,k=re.subn(r'(@ 0x%s), (?:\d+|SIZE) bytes'%r.upper(),r'\1, %s bytes'%sz[r],t,1)
        if not k: print(r,'no size',re.findall('Retail:.*',t)[:1])
    else: print(r,'not measured')
    if t!=o: open(f,'w',encoding='latin1',newline='').write(t)
