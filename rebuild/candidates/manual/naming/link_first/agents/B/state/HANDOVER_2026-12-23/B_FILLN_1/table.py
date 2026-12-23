def vec(t): return 'std::vector<%s>'%t
D='one-source:caller-binding'
def uf(a,t,c): return (a,'std','uninitialized_fill_n<%s*, unsigned int, %s>'%(t,t),'its only caller, std::vector<%s>::_M_fill_insert 0x%s, binds this address under this spelling'%(t,c),D)
TC='ETutorialCategory'; CP='CCountedPointer<NUISystem::CComponent>'
T=[('0040e130','std::_Deque_base<%s>'%TC,'_M_destroy_nodes','the landed ~deque<ETutorialCategory> 0x00412210 binds this address under this spelling',D),
('0040f470','std::_Deque_base<%s>'%TC,'~_Deque_base','it calls 0x0040E130 of the same deque; every caller is a deque<ETutorialCategory> function',D),
uf('0046420b','EWeaponClass','00464100'),uf('00465a57','CDefString','0046594C'),uf('00466f54','CBrainUpdateZone','00466E1E'),uf('00467445','CBrainBehaviour','0046730F'),
uf('004699c9','ECreatureGeneratorGenerateType','004698BE'),uf('0046b81d','CMusicEntry','0046B6F6'),uf('0046ccfc','EActionRegisteredType','0046CBF1'),uf('00479875','COpinionDeedReactionDef','00479630'),
uf('0047a6e7','CAbilityTrackDef','0047A4A2'),uf('004e887d','EVillageTaskType','004E8772'),uf('004ea0e3','NParticleAttachment::CParticleAttachmentInfo','004E9FBC'),uf('004eb5bb','CExplosionRing','004EB494'),
('00513a00','std','__uninitialized_fill_n<CWorldMap::CPlayerPositionInfo*, unsigned int, CWorldMap::CPlayerPositionInfo>','std::vector<CWorldMap::CPlayerPositionInfo>::vector(unsigned int) 0x00515720 binds this address under this spelling',D),
('0059ab7c','std::_Vector_base<%s >'%CP,'_Vector_base','its only caller, the copy constructor of std::vector<%s > 0x0059AE54, binds this address under this spelling'%CP,D),
('005ba7f9','std','find<EClothingSuitPart*, EClothingSuitPart>','its only caller, CTCInventoryClothing::AddClothingToThing 0x005B43A2, searches a vector<EClothingSuitPart>; it forwards to the landed __find 0x005BA30D of this element',D),
('005c2aa9',vec('NInventory::CItem'),'resize','Ego_r.pdb and FableWin.pdb',None),
('00656a40',vec('C2DCoordI'),'_M_fill_insert','its caller is resize(n, x) 0x00656FAB of the same vector; its callee 0x00618550 is _M_insert_overflow of vector<C2DCoordI>',D),
('00656fab',vec('C2DCoordI'),'resize','called by resize(n) 0x00657069 of the same vector and by the CDrawQuickAccessIcons constructor 0x00652F0A on EffectPositions, a vector<C2DCoordI> in Ego_r.pdb',D),
('0085de40',vec('NThingMap::CThingMapCell'),'vector','_M_insert_overflow 0x0085EAA0 of vector<vector<NThingMap::CThingMapCell> > binds this address under this spelling',D),
('008b2140','std','__copy<const CCombatAction*, CCombatAction*, int>','std::vector<CCombatAction>::operator= 0x008B3180 binds this address under this spelling',D),
('008b2580','std','__uninitialized_copy<const CCombatAction*, CCombatAction*>','std::vector<CCombatAction>::operator= 0x008B3180 binds this address under this spelling',D),
('00b28f60','std','__uninitialized_fill_n<CCamera*, unsigned int, CCamera>','std::vector<CCamera>::_M_insert_overflow 0x00B29840 binds this address under this spelling',D),
('00b82cc0','std','__uninitialized_copy<CCountedPointer<CParticleSimulation>*, CCountedPointer<CParticleSimulation>*>','_M_insert_overflow 0x00B83970 and _M_fill_insert 0x00B83B00 of vector<CCountedPointer<CParticleSimulation> > bind this address under this spelling',D),
('00b95f60','std','__uninitialized_copy<CCountedPointer<CUnprovenPointee_00b97cb0>*, CCountedPointer<CUnprovenPointee_00b97cb0>*>','_M_insert_overflow 0x00B97CB0 and _M_fill_insert 0x00B97E90 of the same vector bind this address under this spelling; the pointed-to class is not known',D),
('00c29580',vec('PKCHandleBasedMemoryPool::CHeader*'),'_Ufill','its only caller, _Insert_n of the same vector 0x00C295B0, binds this address under this spelling',D)]
MC='std::vector<NThingMap::CThingMapCell>'; MF='the shared stlport/fable_containers.h emits this spelling; '
T+=[('0085e3e0','std','__uninitialized_copy<%s*, %s*>'%(MC,MC),MF+'_M_insert_overflow 0x0085EAA0 of vector<vector<NThingMap::CThingMapCell> > binds this address under it',D),
('0085e440','std','uninitialized_fill_n<%s*, unsigned int, %s>'%(MC,MC),MF+'its only caller is _M_fill_insert 0x0085EBB0 of the same vector',D),
('0085e4c0','std','__copy_backward<%s*, %s*, int>'%(MC,MC),MF+'its only caller is _M_fill_insert 0x0085EBB0 of the same vector',D),
('0085e410','std','fill<%s*, %s>'%(MC,MC),MF+'its only caller is _M_fill_insert 0x0085EBB0 of the same vector',D),
('0085e470','std','__copy<%s*, %s*, int>'%(MC,MC),MF+'0x0085EA40 of the same vector binds this address under it',D),
('0085ebb0','std::vector<%s >'%MC,'_M_fill_insert',MF+'resize 0x0085ED20 of the same vector binds this address under it',D),
('0085dfd0',MC,'operator=','element type and members in Ego_r.pdb (CThingMap::Cells); called by the helpers 0x0085E410, 0x0085E470 and 0x0085E4C0 of the vector of these vectors',D)]
WHY={}
_T1,_W1=T,WHY
D='one-source:caller-binding'; SB='CScriptGameResourceObjectScriptedThingBase'; SF='CScreenFilterSThingByPass'; RE='CGPUScratchBufferTextureManager::CResourceEntry'
T=[('00cd25e8','std','__uninitialized_copy<%s*, %s*>'%(SB,SB),'_M_fill_insert 0x00CD378D of the same vector binds this address under this spelling',D),
('00cd2613','std','__uninitialized_fill_n<%s*, unsigned int, %s>'%(SB,SB),'called by uninitialized_fill_n 0x00CD26D7 of the same vector',D),
('00cd26d7','std','uninitialized_fill_n<%s*, unsigned int, %s>'%(SB,SB),'it forwards to __uninitialized_fill_n 0x00CD2613 of the same element; no landed row calls it',D),
('00cd2afd','std','fill<%s*, %s>'%(SB,SB),'called by _M_fill_insert 0x00CD378D of std::vector<%s>'%SB,D),
('00cd2e65','std','__uninitialized_copy<%s*, %s*>'%(SF,SF),'called by _M_insert_overflow 0x00CD3DCD of std::vector<%s>'%SF,D),
('00cd2e90','std','__uninitialized_fill_n<%s*, unsigned int, %s>'%(SF,SF),'called by _M_insert_overflow 0x00CD3DCD of std::vector<%s>'%SF,D),
('00cd325f','std::vector<%s>'%SB,'_M_clear','called by _M_insert_overflow 0x00CD36DF of the same vector',D),
('00cd3a79','std::vector<%s>'%SB,'push_back','Ego_r.pdb and FableWin.pdb',None),
('00cd3d0b','std::vector<%s>'%SF,'_M_clear','called by _M_insert_overflow 0x00CD3DCD of the same vector',D),
('00d34ec0','std','_Construct<CFireHeartPatternDef, CFireHeartPatternDef>','called by _M_allocate_and_copy 0x00D35020 of std::vector<CFireHeartPatternDef>',D),
('00f37ad0','std','__uninitialized_fill_n<%s*, unsigned int, %s>'%(RE,RE),'called by _M_fill_insert 0x00F381F0 of std::vector<%s>'%RE,D)]
WHY={}
T=_T1+T; WHY={**_W1,**WHY}
_T1,_W1=T,WHY
TD='NScript::CQ_AmbushTradersScript::TeleportData'
T=[('00cdc000','std','__destroy_aux<%s*>'%TD,'~vector 0x00CDD0D0 of std::vector<%s> binds this address under this spelling'%TD,'one-source:caller-binding')]
WHY={}
T=_T1+T; WHY={**_W1,**WHY}
