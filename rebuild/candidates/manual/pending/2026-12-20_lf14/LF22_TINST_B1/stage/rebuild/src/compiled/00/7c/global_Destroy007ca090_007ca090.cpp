// void __fastcall std::__destroy_aux<class CDefPointer<class CCreatureGenerationFamilyDef const> *>(class CDefPointer<class CCreatureGenerationFamilyDef const> *, class CDefPointer<class CCreatureGenera
// Leaf: ??$__destroy_aux@PAV?$CDefPointer@$$CBVCCreatureGenerationFamilyDef@@@@@std@@YIXPAV?$CDefPointer@$$CBVCCreatureGenerationFamilyDef@@@@0ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007CA090; MATCH, and the COMDAT is identical (bytes, relocation names) to the caller's copy.
// Identity (LF23, LF22_TINST_B1; best evidence, one source): the retail caller 0x007C99F0 (CTCCreatureGeneratorCreator::FrameUpdate) binds this address under
//   exactly this spelling (census) and emits a pick-any copy of it that is byte-identical to this function; no PDB name
//   set lists this instance (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ?Destroy_007ca090@@YIXPAUCCountedPointer@@0J@Z.
// Model: the caller 0x007C99F0's own declarations (its directives, forward declarations and type definitions, no function bodies) and one
//   explicit instantiation of the member (FZ2 template-instance generator, tinst3; generated at 61ffd082fe).
#define FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#define FABLE_RETAIL_CARRAY_ORIGINAL_INDEX_BASE_PASS22
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#define FABLE_RETAIL_CARRAY_PUSHBACK
#define FABLE_RETAIL_CREATOR_UPDATE_PASS29
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CTHING_GETSCRIPTNAME
#define FABLE_RETAIL_CTHING_GETSERIALISATIONSECTIONNAME
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHINGMARKER_CREATE
#define FABLE_RETAIL_CTHINGOBJECT_CREATE
#define FABLE_RETAIL_CTCHEROEXPERIENCE
#define FABLE_RETAIL_CTCBASE_PEEKPLAYERMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER_GLOBAL
#define FABLE_RETAIL_CWORLD_PEEKDEFINITIONMANAGER
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER_GET
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHING_ISDEAD_DIRECT
#define FABLE_RETAIL_CTHING_LEVELPERSISTENCE
#define FABLE_RETAIL_CTHING_GETTC_DONOR_NAMES_PASS23
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_ISCREATUREGENERATIONENABLEDFORGROUP
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD    
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CCREATUREDEF_DIALOGUEVOICES
#define FABLE_RETAIL_CCREATUREDEF_SCREENINVENTORIES
#define FABLE_RETAIL_CCREATUREDEF_RESPAWNWAIT
#define FABLE_RETAIL_CTHING_MOREACCESS
#define FABLE_RETAIL_CTHINGAICREATUREINIT_DTOR
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_STLP_VECTOR_AT_INLINE
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCOMBATACTIONBASE_SOUNDCTOR
#define FABLE_RETAIL_CTCSHAPEMANAGER
#define FABLE_RETAIL_CTCCREATUREGENERATOR
#define FABLE_RETAIL_CTCCREATUREGENERATOR_UNDEAD
#include "fable_string.h"
#include "engine/CDefClassBase.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CThingAICreatureInit.h"
#include "engine/ThingAlive.h"
#include "engine/CArray.h"
#include "engine/CDefIndex.h"
#include "engine/CWorld.h"
#include "engine/GFRandom.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CCreatureGenerationFamilyDef.h"
#include "engine/CTCShapeManager.h"
#include "engine/CTCCreatureGenerator.h"
#include "engine/CPlayer.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CTCCreatureGeneratorCreator.h"
#include "engine/CGlobalDef.h"
#include "engine/CDefString.h"
#include "engine/CMainGameComponent.h"
#include "engine/CPlayerManager.h"
#include "engine/CTCHeroExperience.h"
#include "engine/CThingMarker.h"
#include "engine/CThingObject.h"
namespace std {
template<> void vector< CDefPointer<const CCreatureGenerationFamilyDef> >::_M_insert_overflow(iterator position,const CDefPointer<const CCreatureGenerationFamilyDef>& value,const __false_type&,size_type fillLength,bool atEnd);
#ifdef _MSC_VER
#endif
template<> FABLE_FORCEINLINE CDefIndex* FABLE_FASTCALL __uninitialized_copy(CDefIndex* first,CDefIndex* last,CDefIndex* result,const __false_type&);
template<> FABLE_FORCEINLINE CDefIndex* __uninitialized_fill_n(CDefIndex* first,unsigned int n,const CDefIndex& value,const __false_type&);
template<> void vector< CDefIndex >::_M_insert_overflow(iterator position,const CDefIndex& value,const __false_type&,size_type fillLength,bool atEnd);
#ifdef _MSC_VER
#endif
}

template void __fastcall std::__destroy_aux<CDefPointer<CCreatureGenerationFamilyDef const> *>(CDefPointer<CCreatureGenerationFamilyDef const> *, CDefPointer<CCreatureGenerationFamilyDef const> *, std::__false_type const &);
