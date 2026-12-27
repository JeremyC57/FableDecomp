import os
L=os.environ['L']; K='C_HEROCOMBAT_1'; H={}; B="the PDB builds use another STL, so no PDB lists STLport's tree; STLport 4.6 _tree.h; "
for l in open(L+'/v12/hs/handrun.out'):
    q=l.rstrip('\n').split('\t')
    if len(q)==4 and q[0]==q[3]: H[q[0]]=q[1:3]
D={'00450ebb':"called by the tree constructor 0x00451739 of map<EHeroTrainableStatType, long>",
'00450f08':"called by the tree constructor 0x0045177A of map<EHeroTrainableStatType, float>",
'00451739':"called by the default constructor 0x0045324F of map<EHeroTrainableStatType, long>, which FableWin.pdb names",
'0045177a':"called by the default constructor 0x0045326D of map<EHeroTrainableStatType, float>, which FableWin.pdb names"}
with open(L+'/k/'+K+'/DESCRIPTIVE.tsv','w') as f:
    f.write('action\taddress\tsymbol\tbasis\tnote\n')
    for a in sorted(D): f.write('\t'.join(['add',a,H[a][1],'one-source:caller-binding',B+D[a]+'; was:'+H[a][0]])+'\n')
