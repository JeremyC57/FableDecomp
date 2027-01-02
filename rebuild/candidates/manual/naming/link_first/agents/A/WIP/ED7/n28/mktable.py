"""mktable.py : writes TABLE.tsv, the sorted table of the 28 names (no address of them under class b has a caller in Fable.exe, measured by ev.py)"""
import os
R=[]
def r(a,now,c,new,ev,call='none'): R.append((a,now,c,new,ev,call))
P='?$pair@VCCharString@@'
r('00405f40','ToC2DCoordI@C2DVector','ok','unchanged','FableWin.pdb user_profile_manager.obj; the neighbours belong to that object. 004347d0 (C3DVector, display_engine.obj) is the other PDB function with this body')
r('00c46ed0','ToC2DCoordI@C2DVector','b','?ToC2DVectorI@C2DVector@@QBE?AUC2DVectorI@@XZ (descriptive)','stands in the vector file of the sound library (00c46dc0 == , 00c46df0 !=, <, -, +, length, 00c46eb0, 00c46f00 /, 00c46f20 scale); opposite of 00c620b0 ToC2DVectorF@C2DVectorI; the library is in no PDB')
r('0041c150','UnInitialise@CGraphicFrame','b','?ReleaseData@CGraphicFrame@@AAEXXZ','FableWin.pdb ui_sprite.obj has ReleaseData and ~CGraphicFrame there, UnInitialise not; order measured with the members in the order of the PDB: Release, operator=, ReleaseData, GetFrame, ~ = 0041c090 0041c0e0 0041c150 0041c260 0041c700')
r('00a00b90','UnInitialise@CGraphicFrame','ok','unchanged','called by CFrameData::ResetTexture 009fe440, as in FableWin.exe')
r('0041c7e0','_S_minimum@_Rb_tree_node_base','ok','unchanged','direct callers')
r('00ad01f0','_S_minimum@_Rb_tree_node_base','b','_S_minimum of std::_Rb_tree<ulong, pair<const ulong,float>, ...> (static of the template, descriptive: STLport source)','26 bodies in Fable.exe, each followed by _S_maximum; three in lib_3d_quadric_optimiser_internals.obj (00acf450 00ad01f0 00ad0250) and three copy constructors (00ad3a10 set<ulong>, 00ad4210 map<ulong,float>, 00ad5920 map<ulong,CContractionReference>); measured: both follow the same order')
for a,o,t in (('0042fc66','new_frontend_game_component.obj','CFrontEndDef'),('00655230','player_gui_draw_modules.obj','CMeleeCombatAbilityDef'),('00cd23da','dene_scripting_tools.obj','CScriptDef')):
    r(a,'Attach@CIVCountedPointer<CTriangleList>','b','?Reset@?$CDefPointer@$$CBV%s@@@@QAEXPBV%s@@@Z'%(t,t),'FableWin.pdb: the only Reset of a pointer class in %s; FableWin.exe: Release, then store, no count'%o)
r('0044c160 0044f6a0 00a7bf70','CThingComponentSet_dtor','-','solved by C_SMALLVEC_1','')
for a,b,t in (('004a9730','006a2ba0','CThing'),('0050f410','006d4d10','CThingAICreature')):
    r(a,'copy constructor of CIntelligentPointer<%s>'%t,'ok','unchanged','has direct callers'+('; CCategory copy constructor calls it in FableWin.exe too' if t=='CThing' else ''))
    r(b,'copy constructor of CIntelligentPointer<%s>'%t,'b','??$?0V%s@@@?$CIntelligentPointer@V%s@@@@QAE@AAV0@@Z'%(t,t),'both PDBs have this template constructor for a source that is not const; the plain one is the called one')
r('004ad460','std::set<CCharString>::set','ok','unchanged','direct callers')
r('00a2d050','std::set<CCharString>::set','b','??0CAnimationStateBlock@CMeshBankStateBlock@@QAE@XZ','FableWin.pdb engine_resource_manager.obj; the class is one set<CCharString>; its destructor 00a2d090 is the landed neighbour')
r('004b86b0','~pair<CCharString,CSymbolInfo>','b','??$_Destroy@U?$pair@VCCharString@@VCPersistInfo@CRuntimeQuestPersistence@NQuestManager@@@std@@@std@@YIXPAU?$pair@VCCharString@@VCPersistInfo@CRuntimeQuestPersistence@NQuestManager@@@0@@Z','quest_manager.obj (FableWin.pdb) has the pair with CPersistInfo; order measured: ~pair, _G, _Destroy = 004b6a80 004b77a0 004b86b0; 004b6a80 has the name ~pair<..CPersistInfo> in its row already; auto-re-candidates.tsv has the _Destroy name')
r('006fb460','~pair<CCharString,CSymbolInfo>','ok','unchanged','animation_event_manager.obj; ~pair, _G, _Destroy = 006fb460 006fb730 006fb8d0')
r('004cbb80','pair<CIntelligentPointer<CThing>,int>::pair','b','??0?$pair@V?$CIntelligentPointer@VCThing@@@@PAVCTCBase@@@std@@QAE@ABV?$CIntelligentPointer@VCThing@@@@ABQAVCTCBase@@@Z','FableWin.pdb thing.obj has this pair only with CTCBase*; landed neighbour 004cb450 is its _G')
r('0080def0','pair<CIntelligentPointer<CThing>,int>::pair','ok','unchanged','FableWin.pdb tcd_explosion.obj has the pair with int; 0080de90 converts from it')
for x in ('005bc3ed 00643b9f GFGetGraphicFrame','00693140 008f4990 GetActionAnimSetList','00693250 008f4aa0 GetPActionAnimSet'):
    q=x.split(); r(' '.join(q[:-1]),q[-1],'a','unchanged','unnamed namespace: both PDBs have it in two objects with two hashes, and the landed symbols have two')
r('00623c10','__median','(other)','??$__median@VCTestQuest@@VCTestQuestNameCompare@@@std@@YIABVCTestQuest@@ABV1@00VCTestQuestNameCompare@@@Z','not the same name as the other two; the row has a plain function outside std, 21 other rows have the template')
r('00a45a10','__median','(other)','std::__median<C3DSkeletalBoneMorph, bool(*)(const&, const&)>','placeholder type SSortKey_00a45a10; lib_3d_skeletal_morph.obj, the landed sort helpers beside it have this type')
r('00ad0750','__median','(other)','std::__median<QuadricOptimiserInternals::COptimisedVertex::CGroup, bool(*)(const&, const&)>','placeholder type SSortKey_00ad0750; same reason, lib_3d_quadric_optimiser_internals.obj')
r('00765cc0','CObjectAugmentationSoundSet::CObjectAugmentationSoundSet()','ok','unchanged','tc_object_augmentations.obj; order measured: constructor, aux, __default_constructed = 00765cc0 007688e0 00768fa0')
r('00768fa0','CObjectAugmentationSoundSet::CObjectAugmentationSoundSet()','b','??$__default_constructed@VCObjectAugmentationSoundSet@@@std@@YI?AVCObjectAugmentationSoundSet@@PAV1@@Z (descriptive: STLport source)','as above; two landed pairs of the same helpers: 00a606c0/00a60860, 005bb32e/005bb9e4')
r('007f3de0','CDualArrayRecord::~CDualArrayRecord','b','??1CLinearSpline@NBBBMaths@@QAE@XZ','FableWin.pdb tc_lightning_orb.obj; two vector<C3DVector>')
r('0090ba20','CDualArrayRecord::~CDualArrayRecord','b','??1DatagrammPacket@LHNetworkLib@@QAE@XZ','FableWin.pdb LServerSocket.obj; vector<char> and LAddress, which begins with a string')
r('0092b270','__distance','b','std::__distance of list<CThingGameObject*>::const_iterator (descriptive: STLport source)','seven rows 0092b230..0092b2b0 with SListElement_<address> belong to ai_state_group_apprentice_hero.obj (FableWin.pdb: size of list<CThingGameObject*>); order measured: iterator, ++, begin, end, __distance, distance, size = Fable.exe')
r('0092b290','__distance','b','std::distance of the same iterator (two arguments)','as above')
r('0099ef40','SetAsSubString@CCharString','ok','unchanged','direct callers')
r('009a0880','SetAsSubString@CCharString','b','?SetString@CCharString@@IAEXPBDJ@Z','FableWin.pdb lib_char_string.obj; SetAsSubString is a call of it in FableWin.exe; it stands with the inline functions of that object')
r('00a4a8c0','push_back of vector<CLipSyncPhoneme>','ok','unchanged','order measured: vector, then CArray')
r('00a4ab10','push_back of vector<CLipSyncPhoneme>','b','?push_back@?$CArray@VCLipSyncPhoneme@@@@QAEXABVCLipSyncPhoneme@@@Z','both PDBs, lib_speech_analyser.obj; engine/CArray.h has it as a call of the vector one')
for x in ('00bdd3e0 00bf5d30 CEngineLandscapePatch','00c33330 00c3c810 CSalBuffer','00c3d8b0 00c449a0 CCoda2DSource','00c3f0b0 00c55660 CSalSw3DVoice'):
    q=x.split(); r(' '.join(q[:2]),'deleting destructor of '+q[2],'a','unchanged','the first is ??_E (deletes arrays, stands in the class table), the second ??_G; the landed symbols have both names already')
r('00c54ae0 00c5c130','sal_levelToGain','a','unchanged','each has direct callers in its own file only, and its own sal_alog before it')
for x in ('00c89be0 00ca3b10 vorbis_ftoi','00c8db60 00c8f060 00ca17a0 ilog2','00c90d40 00c9dd40 00c9ef70 todB','00c9ec20 00c9fe70 00ca1790 ilog'):
    q=x.split(); r(' '.join(q[:-1]),q[-1],'a','unchanged','static in libvorbis 1.0.1; each has direct callers in its own file only')
open(os.environ['KEEP']+'/n28/TABLE.tsv','w').write('address\tname now\tclass\tright name\tevidence\tcallers that change\n'+''.join('\t'.join(x)+'\n' for x in R)); import collections; print(collections.Counter(x[2] for x in R))
