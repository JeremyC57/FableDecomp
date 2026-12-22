// private: struct std::_Rb_tree_node<struct std::pair<unsigned __int64 const, class CGroupMemberData>> * __thiscall std::_Rb_tree<unsigned __int64, struct std::pair<unsigned __int64 const, class CGroupM
// Leaf: ??$_M_find@_K@?$_Rb_tree@_KU?$pair@$$CB_KVCGroupMemberData@@@std@@U?$_Select1st@U?$pair@$$CB_KVCGroupMemberData@@@std@@@2@U?$less@_K@2@V?$allocator@U?$pair@$$CB_KVCGroupMemberData@@@std@@@2@@std@@ABEPAU?$_Rb_tree_node@U?$pair@$$CB_KVCGroupMemberData@@@std@@@1@AB_K@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00812790; MATCH, and the COMDAT is identical (bytes, relocation names) to the caller's copy.
// Identity (LF23, LF23_ALIAS_3; best evidence, one source): the retail caller 0x00812F20 (CTCCreatureGroup::IsMember) binds this address under
//   exactly this spelling (census) and emits a pick-any copy of it that is byte-identical to this function; no PDB name
//   set lists this instance (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ?_M_find@?$_Rb_tree@_KU?$pair@$$CB_KVCGroupMemberData@@@std@@U?$_Select1st@U?$pair@$$CB_KVCGroupMemberData@@@s....
// Model: the caller 0x00812F20's own declarations (its directives, forward declarations and type definitions, no function bodies) and one
//   explicit instantiation of the member (FZ2 template-instance generator, tinst3; generated at 6ddb236f0f).
// Link: other callers resolve through the alias table (owner decision 2026-12-21, rows with a third caller spelling):
//   0x00812E20 binds this address as ?find@CMemberMap@@QAEPAUCMemberNode@@AB_K@Z
//   0x00812EB0 binds this address as ?find@CMemberMap@@QAEPAUCMemberNode@@AB_K@Z
//   0x00812F70 binds this address as ?find@CGroupMemberMap@@QAEPAUSGroupMemberNode@@AB_K@Z
//   0x00813100 binds this address as ?find@CMemberMap@@QAEPAUCMemberNode@@AB_K@Z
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
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_CONSTFIND_TEMPLATE_BODY      
#define FABLE_RETAIL_STLP_TREE_MFIND_NOINLINE              
#include "engine/CThingAICreature.h"
#include "engine/CGroupMemberData.h"
#include "engine/CTCCreatureGroup.h"

template std::_Rb_tree_node<std::pair<unsigned __int64 const, CGroupMemberData> > * std::_Rb_tree<unsigned __int64, std::pair<unsigned __int64 const, CGroupMemberData>, std::_Select1st<std::pair<unsigned __int64 const, CGroupMemberData> >, std::less<unsigned __int64>, std::allocator<std::pair<unsigned __int64 const, CGroupMemberData> > >::_M_find<unsigned __int64>(unsigned __int64 const &) const;
