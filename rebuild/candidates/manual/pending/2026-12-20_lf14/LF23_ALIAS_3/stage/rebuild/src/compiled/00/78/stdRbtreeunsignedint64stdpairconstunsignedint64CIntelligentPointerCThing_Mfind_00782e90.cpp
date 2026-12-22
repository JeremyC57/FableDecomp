// private: struct std::_Rb_tree_node<struct std::pair<unsigned __int64 const, class CIntelligentPointer<class CThing>>> * __thiscall std::_Rb_tree<unsigned __int64, struct std::pair<unsigned __int64 con
// Leaf: ??$_M_find@_K@?$_Rb_tree@_KU?$pair@$$CB_KV?$CIntelligentPointer@VCThing@@@@@std@@U?$_Select1st@U?$pair@$$CB_KV?$CIntelligentPointer@VCThing@@@@@std@@@2@U?$less@_K@2@V?$allocator@U?$pair@$$CB_KV?$CIntelligentPointer@VCThing@@@@@std@@@2@@std@@ABEPAU?$_Rb_tree_node@U?$pair@$$CB_KV?$CIntelligentPointer@VCThing@@@@@std@@@1@AB_K@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00782E90; MATCH, and the COMDAT is identical (bytes, relocation names) to the caller's copy.
// Identity (LF23, LF23_ALIAS_3; best evidence, one source): the retail caller 0x00783A30 (CTCBoastingCrowdControl::GetCrowd) binds this address under
//   exactly this spelling (census) and emits a pick-any copy of it that is byte-identical to this function; no PDB name
//   set lists this instance (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ?_M_find@?$_Rb_tree@_KU?$pair@$$CB_KV?$CIntelligentPointer@VCThing@@@@@std@@U?$_Select1st@U?$pair@$$CB_KV?$CIn....
// Model: the caller 0x00783A30's own declarations (its directives, forward declarations and type definitions, no function bodies) and one
//   explicit instantiation of the member (FZ2 template-instance generator, tinst3; generated at 6ddb236f0f).
// Link: other callers resolve through the alias table (owner decision 2026-12-21, rows with a third caller spelling):
//   0x00783240 binds this address as ?find@CHeroCrowdMap@@QAEPAU_Rb_tree_node_base@@AB_K@Z
//   0x00783730 binds this address as ?find@CHeroCrowdMap@@QBEPAUCHeroCrowdNode@@AB_K@Z
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBOASTINGCROWDCONTROL
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CQUESTMANAGER
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY_ORIGINAL_CHAIN
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_STLP_TREE_ERASE
#define FABLE_RETAIL_STLP_TREE_FIND_MEMBER_TEMPLATE
#include "engine/CThing.h"
#include "engine/CWorld.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CTCBoastingCrowdControl.h"
#include "engine/CTCCreatureGroupBoastingCrowd.h"
#include "engine/CTCDInternalMarker.h"
#include "engine/ThingAlive.h"

template std::_Rb_tree_node<std::pair<unsigned __int64 const, CIntelligentPointer<CThing> > > * std::_Rb_tree<unsigned __int64, std::pair<unsigned __int64 const, CIntelligentPointer<CThing> >, std::_Select1st<std::pair<unsigned __int64 const, CIntelligentPointer<CThing> > >, std::less<unsigned __int64>, std::allocator<std::pair<unsigned __int64 const, CIntelligentPointer<CThing> > > >::_M_find<unsigned __int64>(unsigned __int64 const &) const;
