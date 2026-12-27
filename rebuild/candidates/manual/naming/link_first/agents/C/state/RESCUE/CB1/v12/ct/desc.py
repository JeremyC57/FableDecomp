import os
L=os.environ['L']; K='C_CTCLIST_1'; H={}; B="the PDB builds use another STL, so no PDB lists STLport's list base and tree; STLport 4.6; "
for l in open(L+'/v12/ct/handrun.out'):
    q=l.rstrip('\n').split('\t')
    if len(q)==4 and q[0]==q[3]: H[q[0]]=q[1:3]
D={'004b8920':"called by the constructors of CTCTargetingAI 0x004DDA37, CTCThingOwner 0x004DDAED, CTCParticleAttachmentTracker 0x004DED6F, CTCKraken 0x004DEFA7, CTCAISummon 0x004DF2D4, CTCCarrying 0x004E748A and CTCVillage 0x0065B400 for a member that both PDBs give as list<CIntelligentPointer<CThing> >",
'00512870':"called by the constructor of CTCVillage 0x0065B400 for a member that both PDBs give as list<CIntelligentPointer<CThingAICreature> >",
'004db72d':"called by the list constructor 0x004E1B46 of list<pair<CIntelligentPointer<CThing>, long> >, which FableWin.pdb names; the member is CTCDExplosiveTrail::ComponentTraps",
'004dbb6d':"called by the tree constructor 0x004DD487 of map<unsigned __int64, CGroupMemberData>",
'004dd487':"called by the map constructor 0x004E4082 of map<unsigned __int64, CGroupMemberData>, which FableWin.pdb names",
'0057988c':"called by ~CTCInventoryExperience 0x0057846F for the member TutorialSoundHandles, which Ego_r.pdb gives as map<CCharString, unsigned long>, and by the map destructor 0x00579B23"}
with open(L+'/k/'+K+'/DESCRIPTIVE.tsv','w') as f:
    f.write('action\taddress\tsymbol\tbasis\tnote\n')
    for a in sorted(D): f.write('\t'.join(['add',a,H[a][1],'one-source:caller-binding',B+D[a]+'; was:'+H[a][0]])+'\n')
