"""descpdb.py KITFOLDER... : (from CB2) every name a kit's DESCRIPTIVE.tsv adds or replaces, searched in the three raw PDB files; a hit = the line is wrong. Control: names that must be found are searched too."""
import sys,os
S='/tmp/claude-0/s/912842151751/scratchpad'; N=[]
for k in sys.argv[1:]:
    p=k+'/DESCRIPTIVE.tsv'
    for l in (open(p) if os.path.exists(p) else []):
        q=l.rstrip('\n').split('\t')
        if q[0] in('add','replace'): N.append((os.path.basename(k.rstrip('/')),q[1],q[2]))
bad=0; ctl=0
for n in ('Ego_r.pdb','FableWin.pdb','Ego_d.pdb'):
    b=open(S+'/pdb/debug tlc/'+n,'rb').read(); ctl+=b'?Clear@CQuadric@QuadricOptimiserInternals@@QAEXXZ\0' in b
    for k,a,s in N:
        if s.encode()+b'\0' in b: bad+=1; print('RAW IN',n,k,a,s[:150])
    del b
print('DESCPDB lines',len(N),'in a PDB',bad,'control',ctl,'of 3' if ctl==3 else 'of 3 INCOMPLETE')
