P2='std::pair<const std::pair<CCharString,CCharString>,CInitialisedValue<unsigned long,0> >'
T={ # container -> (tree class, container class, container dtor)
'sh':(f'std::_Rb_tree<std::pair<CCharString,CCharString>,{P2},...>','std::map<std::pair<CCharString,CCharString>,CInitialisedValue<unsigned long,0> >','~map'),
'ch':('std::_Rb_tree<char,char,...>','std::set<char>','~set'),
'ws':('std::_Rb_tree<CWideString,CWideString,...>','std::set<CWideString>','~set'),
'bi':('std::_Rb_tree<CCharString,std::pair<const CCharString,CBankFileManager::CBankInfo>,...>','std::map<CCharString,CBankFileManager::CBankInfo>','~map'),
'dc':('std::_Rb_tree<unsigned long,std::pair<const unsigned long,CDefPointer<CDefClassBase> >,...>','std::map<unsigned long,CDefPointer<CDefClassBase> >','~map'),
'sy':('std::_Rb_tree<CCharString,std::pair<const CCharString,CArray<unsigned long> >,...>','std::map<CCharString,CArray<unsigned long> >','~map'),
'as':('std::_Rb_tree<CBankFileAsyncData *,CBankFileAsyncData *,...>','std::set<CBankFileAsyncData *>','~set'),
'pr':('std::_Rb_tree<long,std::pair<const long,NProfileTimer::CProfilingInfo>,...>','std::map<long,NProfileTimer::CProfilingInfo>','~map')}
I='std::_Rb_tree_iterator<std::pair<const CCharString,CArray<unsigned long> >,...>'
N={}
for l in '''0098d120 sh _M_erase
0098d320 sh clear
0098d910 sh ~_Rb_tree
0098dbe0 sh D
00999e50 ch _M_erase
00999f50 ch clear
0099a020 ch ~_Rb_tree
0099a0f0 ch D
0099a1f0 ch operator=
009aa880 ws _M_erase
009aad20 ws clear
009ab700 bi ~_Rb_tree
009ab7c0 ws ~_Rb_tree
009ac200 bi D
009ac3c0 ws D
009b6010 dc ~_Rb_tree
009b6f80 dc D
009d4070 sy clear
009d40b0 sy _M_insert
009d4330 sy ~_Rb_tree
009d4380 sy insert_unique
009d4710 sy D
009d7670 as clear
009d7a90 as Cclear
009d7b80 as ~_Rb_tree
009d7e50 as D
009d8460 pr _M_erase
009d84a0 pr clear
009d84e0 pr ~_Rb_tree
009d8570 pr D'''.split('\n'):
    a,t,f=l.split(); c=T[t][0] if f not in('D','Cclear') else T[t][1]; N[a]=(c,T[t][2] if f=='D' else f.lstrip('C'))
N['009d1f90']=(I,'operator++'); N['009d23a0']=(I,'operator--')
CP='std::pair<CCharString,NQuestManager::CRuntimeQuestPersistence::CPersistInfo>'; IC='NCreatureMode::CModeIceTrollGroundSmashIcicleAssault::CIcicleData'
N.update({'0070d510':('CAnimateThing','ClearCombinationAnims'),'0070b8a0':('std::_List_base<CAnimSet>','clear'),'0073cf70':(IC,'~CIcicleData'),'0073dec0':('std','_Destroy<%s >'%IC),
'0078df30':('CTCDivineWrath::PerCreatureInfo','~PerCreatureInfo'),'007936c0':('CTCUnholyPower::PerCreatureInfo','~PerCreatureInfo'),'004b86b0':('std','_Destroy<%s >'%CP),
'00b97d90':('std::_Rb_tree<long,std::pair<const long,CCountedPointer<CEngineSceneMap> >,...>','~_Rb_tree'),'00b98040':('std::map<long,CCountedPointer<CEngineSceneMap> >','~map')})

VW='C3DAnimationSequenceData::C3DVectorWord'; UR='CUnprovenRecord_00ae6c70'
N.update({'00a53650':('std::vector<%s>'%VW,'_M_allocate_and_copy<const %s *>'%VW),'00adb670':('std::_Rb_tree<unsigned long,std::pair<const unsigned long,CVertexGroupBlockOptimiser::CGroupInfo>,...>','_M_insert'),
'00adc120':('std','__copy<const CVertexGroupBlock *,CVertexGroupBlock *,int>'),'00ae4ea0':('std','__uninitialized_copy<%s *,%s *>'%(UR,UR)),'00ae4ee0':('std','__uninitialized_fill_n<%s *,unsigned int,%s >'%(UR,UR)),
'00ae8490':('CArray<C3DGroup2>','push_back')})

N.update({'00aeef40':('NParticleEngine::CParticleEmitter','AddParticleSystem'),'00af0fa0':('std::vector<CCountedPointer<NParticleEngine::CParticleSystem> >','_M_insert_overflow'),'00af0a60':('std','__uninitialized_copy<CCountedPointer<NParticleEngine::CParticleSystem> *,CCountedPointer<NParticleEngine::CParticleSystem> *>'),'00af0aa0':('std','__uninitialized_fill_n<CCountedPointer<NParticleEngine::CParticleSystem> *,unsigned int,CCountedPointer<NParticleEngine::CParticleSystem> >')})
