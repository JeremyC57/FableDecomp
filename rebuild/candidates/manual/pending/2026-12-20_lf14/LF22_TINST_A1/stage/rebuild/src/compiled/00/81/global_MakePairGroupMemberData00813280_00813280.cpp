// struct std::pair<unsigned __int64, class CGroupMemberData> __cdecl std::make_pair<unsigned __int64, class CGroupMemberData>(unsigned __int64 const &, class CGroupMemberData const &)
// Leaf: ??$make_pair@_KVCGroupMemberData@@@std@@YA?AU?$pair@_KVCGroupMemberData@@@0@AB_KABVCGroupMemberData@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00813280; RELOCATION_MATCH, and the COMDAT is identical (bytes, relocation names) to the caller's copy.
// Identity (LF22, LF22_TINST_A1; best evidence, one source): the retail caller 0x00813010 (CTCCreatureGroup::AddNewMember) binds this address under
//   exactly this spelling (census) and emits a pick-any copy of it that is byte-identical to this function; no PDB name
//   set lists this instance (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ?MakePair_GroupMemberData_00813280@@YA?AUSGroupMemberPairMutable_00813280@@AB_KABVCGroupMemberData@@@Z.
// Model: the caller 0x00813010's own declarations (its directives, forward declarations and type definitions, no function bodies) and one
//   explicit instantiation of the member (FZ2 template-instance generator, LF22 kit tool; generated at 6a7ea7844d).
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCBOASTINGCROWDCONTROL
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY_ORIGINAL_CHAIN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_FIND_MEMBER_TEMPLATE
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_IS_THING_ALIVE
#include "engine/CThingAICreature.h"
#include "engine/CGroupMemberData.h"
#include "engine/CTCCreatureGroup.h"
#include "engine/CWorld.h"
#include "engine/ThingAlive.h"
template std::pair<unsigned __int64, CGroupMemberData> __cdecl std::make_pair<unsigned __int64, CGroupMemberData>(unsigned __int64 const &, CGroupMemberData const &);
