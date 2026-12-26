"""E4_STATICS_1, part 1: static initializer rows as thin rows of the landed exit-destructor row that defines the variable"""
import os,sys; sys.path.insert(0,os.environ['L']+'/tools'); from edlib import *
#   init     exit       variable                                                         bytes address     Ego_r object                         second source
A=[('0121a040','012289b0','GForcedStaticMapUpdateList','0x013B8678','command_line.obj'),
('0121a360','01228b70','CPlayerGui::PGuiDef','0x013B878C','player_gui.obj'),
('0121a430','01228ca0','CTBaseSingletonNoDefaultAlloc<CQuestManager>::PClass','0x013B89FC','quest_manager.obj'),
('0121ae80','01229120','CAnimationEntry::RegisteredComponentsByType','0x013B8C28','animation_set.obj'),
('0121ae20','01229030','CTCInventoryItem::s_CachedThingDef','0x013B8C14','tc_inventory_item.obj'),
('0121ae30','01229060','CTCInventoryItem::s_CachedItemDef','0x013B8C18','tc_inventory_item.obj'),
('0121dfb0','01229210','CPhysicalPrimitiveInit::RegisteredPrimitives','0x013BA888','tc_hit_locations_def.obj'),
('0121e0b0','01229340','DEFAULT_CAMERA_MODE_DEF','0x013BA8D8','game_camera_manager.obj'),
('0121e180','01229400','CTBaseSingleton<CSkeletalMorphResourceManager>::PClass','0x013BAB10','skeletal_morph_resource_manager.obj'),
('0121ed80','01229a10','CTCCreatureModeManager::CModeBase::BaseFilter','0x01382438','tc_creature_mode_manager.obj'),
('01224070','0122a6c0','CXMVPlayer::PlayerFont','0x013CA7F0','lib_xmv_player.obj'),
('01224240','0122a9a0','CMemoryAllocator::Deallocator','','lib_memory_allocator.obj'),
('012248d0','0122ad80','CEngineClothSimulationMeshBase::StaticParticleSims','0x014378B8','Engine_Simulation_Manager.obj')]
for i,d,n,ad,o in A:
    fresh(i); p=path(i); t,nl=rd(p); q=path(d).split('src/compiled/')[1]; old=t.rstrip().split('\n')[-1].strip().rstrip(';').split()[-1]
    wr(p,"// `dynamic initializer for '%s'' -- the static%s has nothing to construct at run time; registers its exit destructor with atexit\n// Leaf: _$E1\n// Retail: Fable.exe (TLC, VC7.1) function @ 0x%s, 12 bytes: `push 0x%s ; call _atexit ; pop ecx ; ret`.\n// Name: Ego_r.pdb %s and FableWin.pdb have `dynamic initializer for '%s''; the landed exit destructor 0x%s names the same static (kit E4_STATICS_1; was %s).\n// Shape: the variable is defined in the row of its exit destructor; the compiler writes both functions from that definition.\n#include \"../src/compiled/%s\"\n"%(n,(' ('+ad+')') if ad else '',i.upper(),d,o,n,d.upper(),old,q),nl)
