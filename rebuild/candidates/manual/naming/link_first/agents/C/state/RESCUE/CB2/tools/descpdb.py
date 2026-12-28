"""descpdb.py KIT : every name that extra/KIT/DESCRIPTIVE.tsv adds or replaces, against the three PDB name sets and the PDB files as raw bytes; a hit means the line is wrong (the name is proven, the note "in no PDB" false)"""
import sys,os
S='/tmp/claude-0/s/912842151751/scratchpad'; K=sys.argv[1]; p=S+'/lanes/CB2/extra/%s/DESCRIPTIVE.tsv'%K; bad=0
if not os.path.exists(p): print('DESCPDB',K,'lines 0 in a PDB 0'); sys.exit()
N=[l.rstrip('\n').split('\t') for l in open(p) if l.split('\t')[0] in('add','replace')]; G=S+'/wt_coord/ghidra_out/'
for n,f in (('Ego_r.pdb','egor_pdb_names.tsv'),('FableWin.pdb','fablewin_pdb_names.tsv'),('Ego_d.pdb','egod_carved_names.tsv'),('Ego_d.pdb functions','egod_carved_functions.tsv')):
    t={x for l in open(G+f,encoding='latin-1') for x in l.rstrip('\n').split('\t')}
    for q in N:
        if q[2] in t: bad+=1; print('IN',n,q[1],q[2][:150])
for n in ('Ego_r.pdb','FableWin.pdb','Ego_d.pdb'):
    f=S+'/pdb/debug tlc/'+n
    if not os.path.exists(f): print('no file',n); continue
    b=open(f,'rb').read()
    for q in N:
        if q[2].encode()+b'\0' in b: bad+=1; print('RAW IN',n,q[1],q[2][:150])
    del b
print('DESCPDB',K,'lines',len(N),'in a PDB',bad)
