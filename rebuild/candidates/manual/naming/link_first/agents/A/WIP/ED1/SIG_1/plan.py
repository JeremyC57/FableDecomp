import os,collections,subprocess,sys,re
L=os.environ['L']; PR='rebuild/candidates/manual/naming/link_first/name_risk/research/POINTER_REFERENCE.tsv'
P={l.split('\t')[0]:l.rstrip('\n').split('\t')[2] for l in open(PR)}
P.update({'0067f870':'?TransferBinaryIn@?$CPersistTraits@VCPhysicalPrimitiveInit@@@@QAEXAAVCMemoryDataInputStream@@AAVCPhysicalPrimitiveInit@@@Z','004ea2c9':'?TransferBinaryIn@?$CPersistTraits@VCReplaceableMeshes@NGraphicAppearance@@@@QAEXAAVCMemoryDataInputStream@@AAVCReplaceableMeshes@NGraphicAppearance@@@Z',
'00637980':'?RemoveMapwhoNodeFromCell@CThingMapManager@NThingMap@@IAEXAAVCThingMapCell@2@AAVCMapwhoNode@2@@Z','0067f810':'?SetPPrimitiveFromType@CPhysicalPrimitiveInit@@QAE_NW4EPhysicalPrimitiveType@NHitLocations@@@Z','006c78f0':'?TransferOut@?$CPersistTraits@U?$pair@JPAVCOpinionDeed@@@std@@@@QAEXAAVCPersistContext@@AAVCCharString@@AAU?$pair@JPAVCOpinionDeed@@@std@@@Z',
'007eb2d0':'??0CCreatureAction_AddRealObjectToInventory@@QAE@AAVCThingCreatureBase@@AAVCThingObject@@@Z','007fb270':'?GetClosestTentacleToTarget@CTCKraken@@AAE_NAAV?$_List_iterator@V?$_List_val@V?$CIntelligentPointer@VCThing@@@@V?$allocator@V?$CIntelligentPointer@VCThing@@@@@std@@@std@@@std@@@Z',
'008f63c0':'??0CHeightMap@@QAE@AAVCWorld@@AAVCMap@@ABVCHeightMapInit@@@Z','006b7760':'??0CGameMap@@AAE@AAVCWorld@@AAVCMap@@ABVCGameMapInit@@@Z','00820080':'?GetGroundSizeZAt@CMap@@IBEMABVC2DCoordI@@@Z','0081fcc0':'?GetWaterSizeZOffsetAt@CMap@@IBEMABVC2DCoordI@@@Z','008803e0':'?HasSphereSphereCollidedAt@CTCPhysicsBase@@IBE_NABV1@ABVC3DVector@@AAVCPhysicsCollideResponse@@@Z',
'0091db50':'?GetEnemy@CAIStateGroup_EnemyCreatureBase@@IBEPAVCThingCreatureBase@@XZ','00663510':'?InitialiseMovementSpeed@CThingCreatureBase@@IBEXAAMABVCCharString@@@Z'})
SS={l.split('\t')[0]:l.split('\t')[1] for l in open('rebuild/oracles/self_symbols.tsv',errors='replace') if '\t' in l}
mine={l.strip() for l in open(os.environ['S']+'/p7_inflight/ED1.txt')}
U=collections.defaultdict(list)
for l in open(L+'/sig_users.txt'):
    t,a,s=l.rstrip('\n').split(' ',2); U[t].append((a,s.split('\t')[0]))
rows=set(); 
for t in open(L+'/sig_homes.txt').read().split():
    if t not in P: print('no pdb',t); continue
    ed=[(a,s) for a,s in U[t] if s!=P[t]]; print(t,'mine' if t in mine else 'OTHER','done' if SS.get(t)==P[t] else '','| all',len(U[t]),'| to edit',' '.join(a+('' if a in mine else '~') for a,_ in ed)); rows|={t}|{a for a,_ in ed}
    open(os.environ['KEEP']+'/SIG_1/plan.tsv','a').write('%s\t%s\t%s\n'%(t,P[t],' '.join(a for a,_ in ed)))
print(len(rows),'rows'); open(L+'/sig_rows.txt','w').write('\n'.join(sorted(rows))+'\n')
