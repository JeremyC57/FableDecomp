# desc.py (run by mkkit.sh): desc3.py writes the class lines; descriptive are only the STLport instances whose spelling changes
import os,subprocess
L=os.environ['L']; K='C_OPENTAB_5'; subprocess.run(['python3',L+'/v12/pk/desc3.py',K,L+'/v12/m5'],check=True)
own={q[0]:(q[1],q[2]) for q in (l.rstrip('\n').split('\t') for l in open(L+'/k/%s/HAND.tsv'%K)) if len(q)>3 and q[0]==q[3]}
B="no PDB lists this STLport 4.6 instance (the PDB builds use another STL); "
D={'004857bc':B+'_tree.h, _Rb_tree_base(const allocator_type&); its one call, at 0x00485ACC, is in the tree constructor 0x00485AC5 of std::map<CWideString, bool>, the type of a member of CTCInGameMenu',
   '00485ac5':B+'_tree.h, _Rb_tree(const _Compare&, const allocator_type&); its one call, at 0x00486064, is in the map constructor 0x00486055, whose name FableWin.pdb and Ego_d.pdb list',
   '006b6f50':B+"_construct.h, __destroy_aux over CEnvironmentThemePriorityStack, the element of CEnvironment::PriorityStackChannels; its calls are in the vector's functions 0x006B6FF0 and 0x006B7130 and in CEnvironment::~CEnvironment 0x006B7380"}
with open(L+'/k/%s/DESCRIPTIVE.tsv'%K,'w') as f:
    f.write('action\taddress\tsymbol\tbasis\tnote\n')
    for a in sorted(D): f.write('\t'.join(('add',a,own[a][1],'one-source:caller-binding',D[a]+'; was:'+own[a][0]))+'\n')
subprocess.run(['python3',L+'/t/labelev.py',K,L+'/pm/rawname_m5.out'],check=True)
# the thin row 005dae40 takes the compiler flags of its unit 005da6a0 (without /Oa)
p=L+'/k/%s.spec.tsv'%K; t=open(p).read(); x='005dae40\t=flags\t/O2 /Oy /W3 /Oa\t/O2 /Oy /W3\n'
t=''.join(l+'\n' for l in t.split('\n') if l and not l.startswith('005dae40\t=flags')); open(p,'w').write(t+x)   # desc3.py writes a line of its own for the flags folder
