# fixthunk.py : the GScratchBuffer thunk 0x0122A9F0 pieces of P4B_T9F, named for P4B_STL3 (run from the clean worktree root)
import os, hashlib, glob
S=os.environ['S']; K=S+'/p4b/kits/P4B_T9F'; sha=lambda b: hashlib.sha1(b).hexdigest()
THK='rebuild/src/compiled/01/22/global_GlobalMethodTailThunk0122a9f0_0122a9f0.cpp'; TST='rebuild/tests/01/22/global_GlobalMethodTailThunk0122a9f0_0122a9f0_test.cpp'
INIT=glob.glob('rebuild/src/compiled/01/22/*_01224270.cpp')[0]
t=open(f'{K}/stage/{THK}').read().replace('P4B_T9F','P4B_STL3').split('\n')
t[0]="// `dynamic atexit destructor for 'GScratchBuffer'' -- destroys the static GScratchBuffer at exit (??1CInitBaseClass@@UAE@XZ)"
t[3]="// Name: Ego_r.pdb .\\Release\\lib_global_data.obj proc 6 / FableWin.pdb .\\Debug\\lib_global_data.obj proc 10: `dynamic atexit destructor for 'GScratchBuffer'' (two PDBs; the objects agree)."
t[4]="//   The static: ?GScratchBuffer@@3VCScratchBuffer@@A (0x013CB498), defined by the initializer row's TU (respelt in P4B_EP9, 641c2ebe6e)."
t='\n'.join(t); open(f'{K}/stage/{THK}','w').write(t)
u=open(f'{K}/stage/{TST}').read().replace('dynamic atexit destructor of CUnprovenGlobal_013CB498','dynamic atexit destructor of GScratchBuffer').replace('P4B_T9F','P4B_STL3'); open(f'{K}/stage/{TST}','w').write(u)
fl=open(K+'/FILES.tsv').read().rstrip('\n').split('\n')
for i,l in enumerate(fl[1:],1):
    q=l.split('\t'); b=open(f'{K}/stage/{q[0]}','rb').read(); q[1]=sha(b); q[2]=str(b.count(b'\n')); q[3]=q[3].replace('P4B_T9F','P4B_STL3'); fl[i]='\t'.join(q)
open(K+'/FILES.tsv','w').write('\n'.join(fl)+'\n')
open(K+'/OWNERS.tsv','w').write('address\tleaf\n0122a9f0\t_$E2\n')
open(K+'/DATUM_WITNESSES.tsv','w').write('row\tdatum_target\tsymbol\trow_sha1\tnote\n0122a9f0\t013cb498\t?GScratchBuffer@@3VCScratchBuffer@@A\t'
    +sha(t.encode()+open(INIT,'rb').read())+"\tP4B_STL3: the thin row's compiled _$E2 binds this datum (reloc_identity, EP0 screen); R501-1; hash = naming_status.row_sha1 (thin file + owner, R503-6)\n")
open(K+'/ORACLE_EDITS.tsv','w').write("address\tfield\told\tnew\n0122a9f0\tname\t`dynamic atexit destructor for 'GScratchBuffer'`\t`dynamic atexit destructor for 'GScratchBuffer''\n")
print(open(K+'/FILES.tsv').read())
