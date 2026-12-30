"""rawpdb.py: raw search of the three PDB files for every row's own symbol -> rawpdb.tsv (row, Ego_r, Ego_d, FableWin hits, symbol)"""
import re,glob,os
S='SCRATCH'; I=S+'/lanes/CB3/in/C_NENGINE_1/'
D={os.path.basename(f)[:-4]:open(f,'rb').read() for f in glob.glob(S+'/pdb/**/*',recursive=True) if f.lower().endswith('.pdb')}; print({k:len(v) for k,v in D.items()})
o=[]
for r in open('SCRATCH/lanes/CB3/ne1/rows0.txt').read().split():
    if r=='row': continue
    s=re.search(r'^// Leaf: *(\S+)',open('SCRATCH/lanes/CB3/ne1/src/%s.cpp'%r).read(),re.M)[1]
    h=s.encode(); pre=h.split(b'A0x')[0]; p=re.compile(re.escape(h).replace(b'A0x',b'A0x[0-9a-f]{8}')+b'(?![\\w?$@])')   # the hash of an unnamed namespace differs per build
    c=[]
    for k in('Ego_r','Ego_d','FableWin'):
        d=D[k]; n=0; i=d.find(pre)
        while i>=0: n+=bool(p.match(d,i)); i=d.find(pre,i+1)
        c.append(str(n))
    o.append('\t'.join([r]+c+[s]))
open('SCRATCH/lanes/CB3/ne1/rawpdb.tsv','w').write('\n'.join(['row\tEgo_r\tEgo_d\tFableWin\tsymbol']+o)+'\n')
