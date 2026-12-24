CB='one-source:caller-binding'; SI='CVertexShaderInput::CStreamInfo'; PE='NParticleEngine::CParticleEmitterInfo'; A2='N3DPrimitive::CVertexShaderInputAnimated'; S2='N3DPrimitive::CVertexShaderInputStatic'
T=[('00a5e7f0','std','__uninitialized_copy<const %s*, %s*>'%(SI,SI),'shared STLport instance',CB),
('00a5e900','std','__destroy_aux<%s*>'%SI,'shared STLport instance',CB),
('00a90fc0','_global','ConvertAnimatedVertices','a static helper of retail that no PDB set lists; the counterpart for the animated vertex input',CB),
('00a91390','_global','ConvertStaticVertices','a static helper of retail that no PDB set lists; the counterpart for the static vertex input',CB),
('00a98600','std::vector<CCountedPointer<C3DClothPrimitive>>','resize','FableWin.pdb',None),
('00a98680',A2,'CVertexShaderInputAnimated','FableWin.pdb: the class stands in N3DPrimitive',None),
('00a986b0',A2,'CVertexShaderInputAnimated','FableWin.pdb: the class stands in N3DPrimitive',None),
('00a98710',S2,'CVertexShaderInputStatic','FableWin.pdb: the class stands in N3DPrimitive',None),
('00a98740',S2,'CVertexShaderInputStatic','FableWin.pdb: the class stands in N3DPrimitive',None),
('00ab4450','std','__uninitialized_copy<%s*, %s*>'%(SI,SI),'shared STLport instance',CB),
('00ab4540','std::vector<%s>'%SI,'_M_insert_overflow','shared STLport instance',CB),
('00ab4690','CVertexShaderInput',"`scalar deleting destructor'",'Ego_d.pdb; slot 0 of the class table 0x0129EA08',None),
('00ac44c0','CVertexStreamConverter','CVertexStreamConverter','Ego_r.pdb and FableWin.pdb',None),
('00adbff0','std::map<unsigned long, CVertexGroupBlockOptimiser::CGroupInfo>','operator[]','Ego_r.pdb and FableWin.pdb',None),
('00af1b30','std','__copy_backward<%s*, %s*, int>'%(PE,PE),'shared STLport instance',CB),
('00b2ec80','std::vector<CGraphicFrame>','vector','FableWin.pdb',None),
('00b840a0','std::vector<CCountedPointer<CParticleSimulation>>','resize','Ego_r.pdb and FableWin.pdb',None),
('00cd2b1c','std::_Rb_tree<CCharString, std::pair<CCharString const, EScriptActiveStatus>>','_M_find<CCharString>','shared STLport instance',CB)]
_s='the PDB builds use another STL, so no PDB lists this STLport member; '
WHY={'00a90fc0':'no PDB set lists the function; it converts the vertices of an animated primitive with a CVertexShaderInputAnimated and CVertexStreamConverter::ConvertStream; called by C3DPrimitive2::ConvertToVBFormatAnimated 0x00A91180',
'00a91390':'no PDB set lists the function; it converts the vertices of a static primitive with a CVertexShaderInputStatic and CVertexStreamConverter::ConvertStream; called by C3DPrimitive2::ConvertToVBFormatStatic 0x00A92740',
'00a5e7f0':_s+'called by vector<CVertexShaderInput::CStreamInfo>::operator= 0x00A5E9C0','00a5e900':_s+'member for CVertexShaderInput::CStreamInfo; called by the destructor 0x00A5EB70 and the two converters',
'00ab4450':_s+'called by _M_insert_overflow 0x00AB4540','00ab4540':_s+'called by push_back 0x00AB4640',
'00af1b30':_s+'member for NParticleEngine::CParticleEmitterInfo; called by _M_fill_insert 0x00AF2010','00cd2b1c':_s+'the map of script states; called by GetScriptActiveStatus 0x00CBF9CF'}
_T1,_W1=T,WHY
CB='one-source:caller-binding'; TE='NGameText::CDataBankTextEntry'
T=[('007719c0','CDefinitionManager','GetDef<COpinionSourceDef>','FableWin.pdb',None),
('0098ba10','CCountedPointer<CShaderResource>','DeleteData','FableWin.pdb',None),
('009ca4c0','std','__uninitialized_copy<%s*, %s*>'%(TE,TE),'shared STLport instance',CB),
('009e6a70','std','__find_if<std::pair<CCharString, CSymbolMap::CSymbolInfo>*, CPred_HasGroupName>','shared STLport instance',CB),
('009e9900','std','__copy<unsigned char const*, std::back_insert_iterator<CArray<unsigned char>>, int>','shared STLport instance',CB),
('00bf5fe0','std::vector<std::pair<C3DBoundingBox, CWaterPatchMesh*>>','push_back','shared STLport instance',CB)]
_s='the PDB builds use another STL, so no PDB lists this STLport member; '
WHY={'009ca4c0':_s+'member for NGameText::CDataBankTextEntry; called by vector<CDataBankTextEntry>::reserve 0x009CB1F0',
'009e6a70':_s+'called by remove_if with CPred_HasGroupName 0x009E7380 (Ego_r.pdb and FableWin.pdb)',
'009e9900':_s+'copies the bytes of a CMemoryFile into its CArray<unsigned char>; called by the copy constructor 0x009E99C0',
'00bf5fe0':_s+'the element type is that of the overflow member 0x00BF5EE0, which it calls; called by RenderForegroundWater 0x00BF44A0 (Ego_r.pdb has it as CArray::push_back)'}
T=_T1+T; WHY={**_W1,**WHY}

T=T+[('00750e20','CTCExplodingObject','OnDie','Ego_r.pdb and FableWin.pdb; slot 13 of the vftable 0x01269674',None)]
