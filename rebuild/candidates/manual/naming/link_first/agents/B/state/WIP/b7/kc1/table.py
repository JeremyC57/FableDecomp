CB='one-source:caller-binding'
T=[('004dce57','CTCSoundAtmosphereVillage','CTCSoundAtmosphereVillage','FableWin.pdb; Ego_r.pdb has the base constructor 0x007F5370 with the same argument',None),
('0056cb40','std','make_pair<NUISystem::CMenuEntry*, CQuestManager::CBoast>','the landed 0x0056AD40 binds this address under this spelling; the copied pair member is CBoast (0x004B73A0)',CB),
('0074fae0','std::vector<CThingObject*,std::allocator<CThingObject*>>','push_back','FableWin.pdb; 0x00938DB0 and 0x009438F0 bind it',None),
('0080e530','_global','ForEachIf<CThing**, CThingFilter_IsThrownByExplosion, CApplyAdditionalExplosiveImpulseIfInsideRing>','Ego_r.pdb has the instance with the debug iterator; the filter is a class there',None),
('0080e5d0','_global','ForEachIf<CThing**, CThingFilter_IsThrownByExplosion, CApplyAdditionalExplosiveImpulseIfInsideSmearedLine>','Ego_r.pdb has the instance with the debug iterator; the filter is a class there',None),
('0080eb40','std::back_insert_iterator<std::vector<CThing*> >','operator=','STLport member; its call at 0x0080EB72 is vector<CThing*>::_M_insert_overflow 0x00436AC0',CB),
('0080ebe0','std','transform','STLport function; its call at 0x0080EC24 is vector<CThing*>::_M_insert_overflow 0x00436AC0',None),
('00918150','CAIStateGroup_Gaze','~CAIStateGroup_Gaze','FableWin.pdb; compiler-generated in all three PDBs; its callers are the deleting destructors of the three derived classes',None),
('00a5dde0','std','__uninitialized_copy','STLport function; its only caller is vector<CVertexStreamFormat::CDataElement>::operator= 0x00A5E4D0',CB),
('00a5e4d0','std::vector<CVertexStreamFormat::CDataElement>','operator=','FableWin.pdb; 0x00A5E830 copies CVertexShaderInput::CStreamInfo, whose member this is',None),
('00c5c130','_global','sal_levelToGain','static symbol of CODAApi.lib SalSw2DVoice.obj (GameCODA SDK)','one-source:gamecoda-sdk'),
('00f3faa0','std::vector<CArray<unsigned short> >','push_back','STLport member; its callee 0x00F3F890 is landed as _M_insert_overflow of this vector',CB)]
WHY={'00c5c130':'static symbol of CODAApi.lib SalSw2DVoice.obj (GameCODA); no PDB covers libpk; 00C54AE0 is the 3D voice object copy of the same static; the caller 00C5CA60 binds it','0056cb40':'the landed 0x0056AD40 binds this address under this spelling; no PDB set lists this STLport instance','0080eb40':'STLport member over vector<CThing*>, from its call to 0x00436AC0; no PDB set lists this instance','00a5dde0':'STLport function, from its only caller 0x00A5E4D0; no PDB set lists this instance','00f3faa0':'STLport member, from its callee 0x00F3F890; no PDB set lists this instance'}
