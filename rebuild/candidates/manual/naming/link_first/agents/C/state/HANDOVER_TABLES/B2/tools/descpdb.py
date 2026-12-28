"""descpdb.py PDBFOLDER KITFOLDER...: DESCRIPTIVE.tsv symbols that stand in a raw PDB file (a descriptive line is wrong then); expected 0."""
import sys,glob,re,os
P={}
for d,_,fs in os.walk(sys.argv[1]):
    for f in fs:
        if f.lower().endswith('.pdb') and os.path.getsize(d+'/'+f)>3e6: P[f]=open(d+'/'+f,'rb').read()
bad=n=0
for k in sys.argv[2:]:
    for l in open(k+'/DESCRIPTIVE.tsv'):
        q=l.rstrip('\n').split('\t')
        if len(q)<3 or not q[2].startswith('?') or q[0]=='delete': continue
        n+=1; s=q[2].encode(); h=[f for f,b in P.items() if b.find(s+b'\0')>=0]
        if h: bad+=1; print('IN A PDB',q[1],q[2],h)
print('PDB files',len(P),'lines',n,'standing in a PDB',bad)
