TP='NPlayerTargeting::CTargetPoint'; LI='NThingMap::CMapwhoLevelInfo'; CV='std::vector<NThingMap::CThingMapCell>'; CB='one-source:caller-binding'
T=[('00806c00','std','__uninitialized_copy<%s*, %s*>'%(TP,TP),'shared STLport instance',CB),
('00806ea0','std','__copy<const %s*, %s*, int>'%(TP,TP),'shared STLport instance',CB),
('00806e10','std','__copy<%s*, %s*, int>'%(TP,TP),'shared STLport instance',CB),
('00807980','std','__uninitialized_copy<const %s*, %s*>'%(TP,TP),'shared STLport instance',CB),
('0082cb70','std','__uninitialized_copy<CMinimapData*, CMinimapData*>','shared STLport instance',CB),
('0091ad70','std::list<CThingObject*>','remove','FableWin.pdb has the instance; called by AcquireWorkSpot 0x0091B010',None),
('0085d680','std','fill<%s*, %s>'%(LI,LI),'shared STLport instance',CB),
('0085d7a0','std','__uninitialized_fill_n<%s*, unsigned int, %s>'%(LI,LI),'shared STLport instance',CB),
('0085d870','std','__copy_backward<%s*, %s*, int>'%(LI,LI),'shared STLport instance',CB),
('0085db50','std','__uninitialized_copy<%s*, %s*>'%(LI,LI),'shared STLport instance',CB),
('0085e200','std::vector<%s>'%LI,'_M_insert_overflow','shared STLport instance',CB),
('0085e570','std::vector<%s>'%LI,'_M_fill_insert','shared STLport instance',CB),
('0085de40',CV,'vector','copy constructor; shared STLport instance',CB),
('0085dfd0',CV,'operator=','shared STLport instance',None),
('0085e3e0','std','__uninitialized_copy<%s*, %s*>'%(CV,CV),'shared STLport instance',CB),
('0085e440','std','uninitialized_fill_n<%s*, unsigned int, %s>'%(CV,CV),'shared STLport instance',CB),
('0085e4c0','std','__copy_backward<%s*, %s*, int>'%(CV,CV),'shared STLport instance',CB),
('0085e410','std','fill<%s*, %s>'%(CV,CV),'shared STLport instance',CB),
('0085e470','std','__copy<%s*, %s*, int>'%(CV,CV),'shared STLport instance',CB),
('0085ebb0','std::vector<%s>'%CV,'_M_fill_insert','shared STLport instance',CB)]
_t='the PDB builds use another STL, so no PDB lists STLport\'s inner helpers; '
_l=_t+'member for the elements of NThingMap::CThingMap::MapwhoLevelInfo (20 bytes each; Ego_r.pdb and FableWin.pdb); '
_c=_t+'member for the elements of NThingMap::CThingMap::Cells (vector<vector<CThingMapCell> >; Ego_r.pdb and FableWin.pdb); '
_p=_t+'member for NPlayerTargeting::CTargetPoint (28 bytes); '
WHY={'00806c00':_p+'called by _M_insert_overflow 0x008092D0','00806ea0':_p+'called by vector::operator= 0x008085C0','00806e10':_p+'called by vector::erase 0x00808520','00807980':_p+'called by vector::operator= 0x008085C0','0082cb70':_t+'member for CMinimapData; called by _M_insert_overflow 0x0082CD80',
'0085d680':_l+'called by _M_fill_insert 0x0085E570','0085d7a0':_l+'called by _M_fill_insert 0x0085E570','0085d870':_l+'called by _M_fill_insert 0x0085E570','0085db50':_l+'called by _M_fill_insert 0x0085E570 and _M_insert_overflow 0x0085E200','0085e200':_l+'called by _M_fill_insert 0x0085E570','0085e570':_l+'called by resize 0x0085E870',
'0085de40':_c+'called by _M_fill_insert 0x0085EBB0','0085e3e0':_c+'called by _M_fill_insert 0x0085EBB0','0085e440':_c+'called by _M_fill_insert 0x0085EBB0','0085e4c0':_c+'called by _M_fill_insert 0x0085EBB0','0085e410':_c+'called by _M_fill_insert 0x0085EBB0','0085e470':_c+'called by vector::erase 0x0085EA40','0085ebb0':_c+'called by resize 0x0085ED20'}
_T1,_W1=T,WHY
BP='CRandomAppearanceMorph::CBodyPartMesh'; RP='pair<C2DVector, unsigned char>'; CB='one-source:caller-binding'
T=[('009ebd90','CConsoleCommandParameters','AddParameterType','Ego_r.pdb and FableWin.pdb; the constructors 0x009EBB30, 0x009EBB80, 0x009EBC00 and 0x009EBCB0 stand before it, as in the PDBs',None),
('0086d870','std','__uninitialized_copy<%s*, %s*>'%(BP,BP),'shared STLport instance',CB),
('0086e3b0','std::vector<%s>'%BP,'_M_insert_overflow','shared STLport instance',CB),
('008001f0','std','__copy<%s*, %s*, int>'%(RP,RP),'shared STLport instance',CB),
('00800c60','std::vector<%s>'%RP,'erase','shared STLport instance',CB)]
_t='the PDB builds use another STL, so no PDB lists STLport\'s inner helpers; '
WHY={'0086d870':_t+'member for CRandomAppearanceMorph::CBodyPartMesh (24 bytes); called by _M_insert_overflow 0x0086E3B0','0086e3b0':_t+'member for CRandomAppearanceMorph::CBodyPartMesh; called by push_back 0x0086E880',
'008001f0':_t+'member for pair<C2DVector, unsigned char> (9 bytes); called by vector::erase 0x00800C60','00800c60':'member for the 9-byte element of 0x008001F0, pair<C2DVector, unsigned char>; no PDB set lists this STLport instance'}
GP='CTCSmokeGenerator::CGenerationPos'; AP='AttackParticleAndEndPoints'; CW='CCrimeWaitingForBribe'; BI='back_insert_iterator<deque<%s> >'%CW; SP='CCountedPointer<NCameraModes::CSubComponentBase>'
T+=[('00722c90','std','__copy<const %s*, %s*, int>'%(GP,GP),'shared STLport instance',CB),
('00769c00','std','__copy<const %s*, %s*, int>'%(AP,AP),'shared STLport instance',CB),
('0084f130','std','__copy<const %s*, %s*, int>'%(SP,SP),'shared STLport instance',CB),
('007b5400','std','__copy<const %s*, %s, int>'%(CW,BI),'shared STLport instance',CB),
('007b5530','std','__copy_aux<const %s*, %s >'%(CW,BI),'shared STLport instance','one-source:callee-tree'),
('007b5560','std','copy<const %s*, %s >'%(CW,BI),'shared STLport instance','one-source:callee-tree'),
('007b4f70','std::deque<%s>'%CW,'_M_push_back_aux_v','shared STLport instance',CB),
('007b5270','std::'+BI,'operator=','FableWin.pdb has back_insert_iterator<deque<CCrimeWaitingForBribe> >::operator=',None)]
WHY.update({'00722c90':_t+'member for CTCSmokeGenerator::CGenerationPos (20 bytes); called by vector::operator= 0x00722F30','00769c00':_t+'member for AttackParticleAndEndPoints (24 bytes); called by vector::operator= 0x0076B320',
'0084f130':_t+'member for CCountedPointer<NCameraModes::CSubComponentBase>; called by vector::operator= 0x0084F740','007b5400':_t+'member for CCrimeWaitingForBribe (8 bytes) into the deque CTCGuard::PendingCrimes; called by CTCGuard::OnSerialise 0x007B3760',
'007b5530':_t+'the copy dispatch between std::copy and __copy 0x007B5400, which it calls; no other reference in retail','007b5560':_t+'std::copy with __copy_aux expanded: calls __copy 0x007B5400; no other reference in retail',
'007b4f70':_t+'member for CCrimeWaitingForBribe; called by back_insert_iterator::operator= 0x007B5270 and __copy 0x007B5400'})
T+=[('00e2a900','NScript::CQS_ScytheInfoScript','PlayCutscene','Ego_r.pdb and FableWin.pdb; called by CScytheNearOracle::Main 0x00E2A320',None),
('00e80d60','NScript::CV_FishingCompetitionScript::CFishCompOrganiser','PlayCutscene','Ego_r.pdb and FableWin.pdb; called by AskForFish 0x00E80F10 and GetBiggestFishWeight 0x00E81B40',None)]
T=_T1+T; WHY={**_W1,**WHY}
