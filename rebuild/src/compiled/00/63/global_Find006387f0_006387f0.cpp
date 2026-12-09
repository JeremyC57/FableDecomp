// std::__find<NThingMap::CThingMapManager::CThingMapInfo**, NThingMap::CThingMapManager::CThingMapInfo*>(first, last, const value&, const random_access_iterator_tag&) -- STLport 4.6 _algobase.c: four-way unrolled scan with a switch on the remainder
// Leaf: ??$__find@PAPAVCThingMapInfo@CThingMapManager@NThingMap@@PAV123@@std@@YIPAPAVCThingMapInfo@CThingMapManager@NThingMap@@PAPAV123@0ABQAV123@ABUrandom_access_iterator_tag@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006387F0, oracle length 112 bytes, `__fastcall` (first in ecx, last in edx, &value and the
//   tag reference on the stack, `ret 8`).
// Identity (DEF70, run tmap; was the generated stand-in ?Find_006387f0@@YIPAJPAJ0ABJUCIteratorTag@@@Z over long*, "one of 23 bodies of this shape"):
//   (1) retail has two call sites, 0x006383CC (NThingMap::CThingMapManager::RemoveGameMap 0x00638340: `find(ActiveThingMaps.begin(),
//   ActiveThingMaps.end(), pinfo)`, ActiveThingMaps being CArray<CThingMapInfo*> in Ego_r.pdb / FableWin.pdb) and 0x00638B1A, both in the
//   thing-map manager's block; (2) the address sits among that TU's other STLport instances over CThingMapInfo (fill 0x006387C0,
//   __uninitialized_copy 0x00638B80, vector<CThingMapInfo*>::_M_insert_overflow 0x00639090); (3) RemoveGameMap on engine/CThingMapManager.h emits
//   this instance as a pick-any copy that is byte-equal here. STLport spelling (no PDB set carries STLport instance names; FableWin.pdb is a
//   Dinkumware build). Retail folds no identical COMDATs, so this copy belongs to this TU.
// The define set of the landed sibling RemoveGameMap 0x00638340 (the header's PLACE_PASS27 layout branch), without its member opt-ins.
#define FABLE_RETAIL_STLP_FIND_RANDOM_DISPATCH
#define FABLE_RETAIL_STLP_FIND_NOINLINE_BODY        // __find 0x006387F0 out of line, body visible
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_CARRAY                        // CArray operator[] through begin(), as STLport's vector
#define FABLE_RETAIL_CTHINGMAPMANAGER_PLACE_PASS27
#include "engine/C2DExtentsI.h"
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCMAPWHO
#define FABLE_RETAIL_CTCMAPWHO_PASS22_SHARED_NODE
#define FABLE_RETAIL_CTCMAPWHO_SETINMAP
#define FABLE_RETAIL_MAP_VALIDATE
#define FABLE_RETAIL_CTHINGMAPMANAGER
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_TO2D
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_ASSERT_DEAD_ARM
#define FABLE_RETAIL_CTHINGMAP_LAYERINFO
#define FABLE_RETAIL_C2DCOORDI_TOFLOAT
#define FABLE_RETAIL_C2DCOORDI_NOTEQUAL
#define FABLE_RETAIL_C2DCOORDI_ORIGINAL_COMPARE_PASS27
#include "fable_assert.h"
#include "engine/CThing.h"
#include "engine/CTCMapwho.h"
#include "engine/CTCPhysicsBase.h"
#define FABLE_RETAIL_STLP_SET                      // STLport set insert(const value_type&)
#include "stlport/fable_map.h"
#include "stlport/fable_algorithm.h"
#include "engine/CThingMapManager.h"


// CThingMapInfo is a protected nested class of NThingMap::CThingMapManager, which an explicit instantiation at namespace scope cannot name
// under VC7.1 (C2248): a derived class re-exports the type name (a typedef does not enter the decorated name).
namespace NThingMap { class CThingMapInfoName_006387f0 : public CThingMapManager { public: typedef CThingMapInfo T; }; }
typedef NThingMap::CThingMapInfoName_006387f0::T CThingMapInfo_006387f0;

template CThingMapInfo_006387f0** FABLE_FASTCALL std::__find<CThingMapInfo_006387f0**, CThingMapInfo_006387f0*>(
    CThingMapInfo_006387f0**, CThingMapInfo_006387f0**, CThingMapInfo_006387f0* const&, const std::random_access_iterator_tag&);
