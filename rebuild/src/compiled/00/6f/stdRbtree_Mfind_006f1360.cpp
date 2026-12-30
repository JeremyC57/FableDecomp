// std::_Rb_tree::_M_find(const key_type& k) const -- (map<CCharString, CCombatSequenceBase* (__fastcall*)(CThingCreatureBase&, CThingCreatureBase&)>) STLport exact-key lookup over CCharString keys: walk from the root keeping the last node whose key is not less than k, then return it unless it is the header or k is less than its key (then the header, i.e. end())
// Leaf: ??$_M_find@VCCharString@@@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@P6IPAVCCombatSequenceBase@@AAVCThingCreatureBase@@0@Z@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@P6IPAVCCombatSequenceBase@@AAVCThingCreatureBase@@0@Z@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@P6IPAVCCombatSequenceBase@@AAVCThingCreatureBase@@0@Z@std@@@3@@std@@ABEPAU?$_Rb_tree_node@U?$pair@$$CBVCCharString@@P6IPAVCCombatSequenceBase@@AAVCThingCreatureBase@@0@Z@std@@@1@ABVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006F1360, 112 bytes (+ int3 padding), thiscall, `ret 4`; returns the node pointer.
// Identity: `map<CCharString, CCombatSequenceBase* (__fastcall*)(CThingCreatureBase&, CThingCreatureBase&)>`; evidence: the landed CCombatManager::FillCombatSequenceList 0x006EC4F0 calls it on RegisteredCombatSequences (Ego_r CCombatManager +4: map<CCharString, CCombatSequenceBase* (__fastcall*)(CThingCreatureBase&, CThingCreatureBase&)>) and calls the found creator; Ego_r's CCombatSequenceGeneric::OnCreateSpecial takes that same map.
//   Family F012 (17 byte-identical bodies, one COMDAT per tree type): the manifest label "FindPosition" is behavioural.
//   STLport 4.6 _tree.h `_Rb_tree::_M_find` (the out-of-line node lookup behind set/map/multimap find; map and multimap
//   share one `_Rb_tree<K, pair<const K, V>, _Select1st<...>, less<K>, allocator<...> >` instantiation).
// Form: as row 0x009EED20 (the same template function), shared headers.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_LESS_INLINE
#define FABLE_RETAIL_CBASICSTRING_LESS_BODY
#define FABLE_RETAIL_CCHARSTRING_GETASLOWERCASE
#define FABLE_RETAIL_CGENERICVAR_PASS27
#define FABLE_RETAIL_PROCESS_COMMAND_LINE_PASS29
#define FABLE_RETAIL_CCONSOLECOMMAND_CTORS
#define FABLE_RETAIL_CCONSOLE_REGISTEREDINPUTS
#include "engine/CConsole.h"
class CCharString;
class CCombatSequenceBase;
class CThingCreatureBase;
template std::_Rb_tree_node<std::pair<CCharString const, CCombatSequenceBase * (__fastcall *)(CThingCreatureBase &, CThingCreatureBase &)> > * std::_Rb_tree<CCharString, std::pair<CCharString const, CCombatSequenceBase * (__fastcall *)(CThingCreatureBase &, CThingCreatureBase &)>, std::_Select1st<std::pair<CCharString const, CCombatSequenceBase * (__fastcall *)(CThingCreatureBase &, CThingCreatureBase &)> >, std::less<CCharString>, std::allocator<std::pair<CCharString const, CCombatSequenceBase * (__fastcall *)(CThingCreatureBase &, CThingCreatureBase &)> > >::_M_find<CCharString>(CCharString const &) const;
