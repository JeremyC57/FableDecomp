"""e2vars.py: names of the split variables and of the statics behind the _$E2 pairs (PDB: Ego_r and FableWin list the static or its atexit destructor)"""
import pickle,re,os
R=pickle.load(open(os.path.dirname(os.path.abspath(__file__))+'/../work/pdbvars.pkl','rb'))
def full(p):
    l=sorted({n for k in R for n in R[k] if n.startswith('?'+p)}); assert len(l)==1,(p,l); return l[0]
F2='Ego_r and FableWin'
GV,GF=full('GossipVillages@CTCAIScratchpad@@2'),full('GossipFactions@CTCAIScratchpad@@2')
DM=full('DistMap@CTCAvoidRegionExit@@'); DR=full('DebugReadOnlyDrives@CAFile@@'); RA=full('RegisteredActions@CCreatureActionBase@@'); RT=full('RegisteredComponentsByToken@CAnimationEntry@@')
RY=full('RegisteredComponentsByType@CAnimationEntry@@'); PP=full('PProgressDisplay@NProgressDisplay@@')
pair='; the initializer row defines it with the shared class header, the atexit row becomes its thin row'
# address: (symbol, evidence, owner or '')
REAL={'013b8c1c':(RT,F2+': the map from token to component that CAnimationEntry::StatRegisterClass fills'+pair,'0121ae40'),
'013ba8c8':(RA,F2+': used by CCreatureActionBase::StatRegisterClass and GetPActionFromEnum; node 0x1c'+pair,'0121e070'),
'013bae50':(GV,F2+': used by the GossipVillages functions'+pair,'0121f1a0'),'013bae5c':(GF,F2+': used by the GossipFactions functions'+pair,'0121f1e0'),
'013baf00':(DM,F2+': map<CThing*,float>, tree 0x007E8FE0, used by UpdateBestDist'+pair,'0121f430'),
'013bca04':(DR,F2+': set<char>, node 0x14, used by CAFile::ScanNextFile; so the tree 0x00999E50 is _Rb_tree<char>'+pair,'01223d40'),
'013ca86c':('','map node 0x28, erase 0x009D8460, used by no function; lies between the statics of lib_xmv_player and the micro threads: the PDB lists no static of that shape there. Keep g_tree_013ca86c in both rows (one descriptive name); atexit row thin','012240c0'),
'013ca8a8':('_GVertexShaderConstantLayoutEmpty',F2+': GVertexShaderConstantLayoutEmpty (lib_render_manager_2d.obj); the initializer row drops CUnprovenGlobal_013CA8A8, the three functions of CRenderManager2D declare it extern','01224140'),
'013caa38':(PP,F2+': NProgressDisplay::PProgressDisplay (lib_progress_indicator.obj), CCountedPointer<CAProgressDisplay>; both rows declare it extern. One of the two variables that have two storages in the build today; definition in the initializer row of 0x0122A890','009e9fd0'),
'0143782c':('_CLOUD_MAX_XY_DIAMETER',F2+': static const float of Engine_Sky_Renderer; 0x00B61DD0 already defines it and its object holds the initializer 0x01224830 equal to retail (_$E1): that row becomes thin (thin/01224830.cpp)','00b61dd0'),
'0143b8e0':('?CurrentInterpolationInfo@CEngineInternalPrimitiveBase@@2VCEngineInterpolationInfo@@A','PDB class static; definition in the initializer row; only 0x00B31D10 still says g_block_0143b8e0: declare the member of the class header there','01224900'),
'013ca894':('_PActiveScript',F2+': static PActiveScript; one unit of the micro thread file: owner 0x009D8690 (first in address order), 0x009D87F0 and 0x009D8890 thin','009d8690')}
E2N={294:(RT,''),297:(RA,''),308:(GV,''),309:(GF,''),312:(DM,''),314:(DR,'set<char>'),318:('','no name in a PDB: keep g_tree_013ca86c'),
295:(RY,'or RegisteredComponentDefaults: the two vector maps of CAnimationEntry have the same type; this one is read by TransferBinaryIn'),
296:(full('RegisteredPrimitives@CPhysicalPrimitiveInit@@'),F2),325:(full('StaticParticleSims@CEngineClothSimulationMeshBase@@'),F2),
324:(full('PEnvironmentInteraction@NParticleEngine@@'),F2+'; read by GetEnvironmentInteraction'),319:(full('Deallocator@CMemoryAllocator@@'),F2),320:(full('BlankTexture@CTexture@@'),F2),
317:(full('PlayerFont@CXMVPlayer@@'),F2+'; the user is CXMVPlayer::GetCharWidthW; PFont@CMovieSubtitles is the other font pointer of that file'),
306:(full('BaseFilter@CModeBase@CTCCreatureModeManager@@'),F2+'; read by CModeBase::GetAnimFilter'),
303:(full('PGameEventManager@NAnimationEvents@@'),F2+'; read by GetGameEventManager'),304:(full('PSoundEventManager@NAnimationEvents@@'),F2+'; read by GetSoundEventManager'),
298:('?DEFAULT_CAMERA_MODE_DEF@?A0x...@@3V?$CDefPointer@$$CBVCCameraModeDef@@@@A',F2+'; the only such static of game_camera_manager.obj'),
292:(full('MostRecentThingDef@CTCInventoryItem@@'),F2+'; first of the two in the PDB order'),293:(full('MostRecentInventoryItemDef@CTCInventoryItem@@'),F2+'; second of the two in the PDB order'),
288:(full('PClass@CUserProfileManager@@'),F2+'; read by the functions of CUserProfileManager'),
289:(full('PGuiDef@CPlayerGui@@'),F2+'; read by CPlayerGui::PeekGuiDef'),
287:('','a CCharString static of CMainGameComponent\'s file; name not settled'),290:('','a counted pointer read by many classes; name not settled'),299:('','a counted pointer of CWorld::Init and CTCSkeletalMorph; name not settled'),
315:('?NullString@CWideString@@2V1@A','already named; the atexit row only has to become thin')}
