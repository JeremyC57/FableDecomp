// CVectorMap<unsigned long, CDefClassBase::CSubDefInfo, CKeyPairCompareLess<..> >::operator= -- copy the pair vector out of line, then the Dirty flag at +0xd
// Leaf: ??4?$CVectorMap@KVCSubDefInfo@CDefClassBase@@V?$CKeyPairCompareLess@KVCSubDefInfo@CDefClassBase@@@@@@QAEAAV0@ABV0@@Z
// Name fix (NF382): was CTavernTableDef::operator= (its own body is 0x005F9BB2). The only retail caller is the landed
//   CCutsceneDef::operator= 0x00F2A000, which expands the CParentDefClassBase part of the copy and calls this for its SubDefs map;
//   FableWin CParentDefClassBase::operator= calls exactly this CVectorMap<unsigned long, CSubDefInfo>::operator= (definition_manager.obj).
//   The callee 0x00431F90 is the STLport
//   vector<pair<unsigned long, CSubDefInfo> >::operator= (reloc_bindings), the CVectorMap's base, and +0xd is CVectorMap::Dirty.
//   The class is the shared engine/CVectorMap.h; its operator= is inline, so its address is taken here to have the compiler write the copy.
// Retail: Fable.exe (TLC, VC7.1) @ 0x006313A0, 27 bytes, `ret 4`.
// push esi/edi; edi=src; vector::operator=(this,src); this[+0xd]=src[+0xd]; return this
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CVECTORMAP_ASSIGN
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#define FABLE_RETAIL_CCHARSTRING
#include "engine/CDefClassBase.h"
#include "engine/CVectorMap.h"
namespace {
typedef CVectorMap<unsigned long, CDefClassBase::CSubDefInfo> CSubDefMap;
typedef CSubDefMap& (CSubDefMap::*AssignPtr)(const CSubDefMap&);
AssignPtr AddressOfAssign() { return &CSubDefMap::operator=; }
}
