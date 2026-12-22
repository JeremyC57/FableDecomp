// public: __thiscall std::_List_base<class CThingMarker const *, class std::allocator<class CThingMarker const *>>::~_List_base<class CThingMarker const *, class std::allocator<class CThingMarker const 
// Leaf: ??1?$_List_base@PBVCThingMarker@@V?$allocator@PBVCThingMarker@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00615360; RELOCATION_MATCH, and the COMDAT is identical (bytes, relocation names) to the caller's copy.
// Identity (LF23, LF23_ALIAS_4; best evidence, one source): the retail caller 0x00606300 (CTCInventoryMap::OnSerialise) binds this address under
//   exactly this spelling (census) and emits a pick-any copy of it that is byte-identical to this function; no PDB name
//   set lists this instance (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ?SortTreeRecursively_00436900@@YIXPAUTreeList@@@Z.
// Model: the caller 0x00606300's own declarations (its directives, forward declarations and type definitions, no function bodies) and one
//   explicit instantiation of the member (FZ2 template-instance generator, tinst3; generated at 90f6d1f654).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CPLAYERMANAGER
#define FABLE_RETAIL_CGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CREGION
#define FABLE_RETAIL_CCLASSFACTORY
#include "engine/CTCInventoryMap.h"
#include "engine/CPersistContext.h"
#include "engine/CThingMarker.h"
#include "engine/CTCTeleporter.h"
#include "engine/CThingFilter_HasTC.h"
#include "engine/CThingSearchTools.h"
#include "engine/CThingManager.h"
#include "engine/CWorldMap.h"
#include "engine/CRegion.h"
#include "engine/CPlayer.h"
#include "engine/CPlayerManager.h"
#include "fable_game.h"
#include "engine/CWorld.h"
#pragma auto_inline(off)
template<> inline __declspec(noinline) CVectorMap<ETCInterfaceType,CTCBase*>::const_iterator
CVectorMap<ETCInterfaceType,CTCBase*>::LowerBound(const ETCInterfaceType& key) const;
template<> void CThingSearchTools::GetAllLeafThings<CThingMarker,std::list<const CThingMarker*>,CThingFilter_HasTC>(const CThingFilter_HasTC& filter,std::list<const CThingMarker*>& container)const;
namespace std {
template<> void list<pair<const CRegion*,const CRegion*> >::push_back(const pair<const CRegion*,const CRegion*>& value);
}
#pragma auto_inline(on)

template  std::_List_base<CThingMarker const *, std::allocator<CThingMarker const *> >::~_List_base<CThingMarker const *, std::allocator<CThingMarker const *> >();
