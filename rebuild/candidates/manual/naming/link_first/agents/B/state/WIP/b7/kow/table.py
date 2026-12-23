CB='one-source:caller-binding'
T=[('0041c150','CGraphicFrame','~CGraphicFrame','FableWin.pdb 0x01D2D2F0, the first of two neighbours in the sprite unit','one-source:tu-order'),
('0041c700','CGraphicFrame','ReleaseData','FableWin.pdb 0x01D2D310, the second of two neighbours in the sprite unit','one-source:tu-order'),
('00471c79','std::list<COpinionTransientOffset>','_M_create_node','STLport 4.6 _list.h; the list type is in both PDBs; it calls the copy constructor 0x00471C9A',CB),
('00471c9a','COpinionTransientOffset','COpinionTransientOffset','Ego_r.pdb and FableWin.pdb',None),
('00485125','std::pair<const CWideString,bool>','pair','converting constructor; FableWin.pdb; callers 0x0047ED0A and 0x005957D9 (make_pair insert)',None),
('004853bd','std::pair<const CWideString,bool>','pair','copy constructor, STLport 4.6 _pair.h; its caller 0x00485A46 is the tree node factory',CB),
('005813a0','std','copy','its caller 0x0057E2F1 binds this name; STLport 4.6 _algobase.h',CB),
('00581266','std','__copy_aux','only caller std::copy 0x005813A0, only callee std::__copy 0x005810DA; STLport 4.6 _algobase.h',CB),
('005810da','std','__copy','only caller std::__copy_aux 0x00581266, whose iterator is not const; STLport 4.6 _algobase.h',CB),
('006404b0','CEngineManager','RemoveEngine','Ego_r.pdb 0x005A57A0 and FableWin.pdb',None),
('006405b0','std::list<CIEngine*>','remove','FableWin.pdb; called by CEngineManager::RemoveEngine 0x006404B0',None),
('00656d0b','std::deque<std::pair<CCharString,long> >','deque','FableWin.pdb; constructs CDrawGuildSeal::Messages (0x00651904)',None),
('00809210','CThingFilter_ShotFiredByThing','operator()','Ego_r.pdb 0x00802AB0 and FableWin.pdb 0x024DD0A0, in the unnamed namespace of the file',None),
('00b9ab30','CEnginePrimitiveManagerRepeatedStaticMeshes','AddRepeatedStaticMesh','Ego_r.pdb and FableWin.pdb; 0x00B32F70 forwards to it',None),
('00bf9bc0','CLocalDetailPrimitiveRepeatedMesh','SetupPrimitiveDesc','Ego_r.pdb 0x00AAB060 and FableWin.pdb, private',None)]
WHY={'0041c150':'FableWin.pdb has ~CGraphicFrame and ReleaseData as neighbours in the sprite unit; retail has two uncalled equal bodies there; the order alone tells them apart',
'0041c700':'FableWin.pdb has ~CGraphicFrame and ReleaseData as neighbours in the sprite unit; retail has two uncalled equal bodies there; the order alone tells them apart'}
