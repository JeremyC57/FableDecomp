// CWorldMap::CWorldMap(const CMainGameComponent& component, CWorld& world, const C2DBoxI& area, unsigned long granularityShift) -- build an empty world map over the area: one default map info and region, four empty player-position slots, the map-placement grid sized from the granularity, and a fresh thing map manager; sound themes start disabled
// Leaf: ??0CWorldMap@@QAE@ABVCMainGameComponent@@AAVCWorld@@ABVC2DBoxI@@K@Z
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12). Also: the local C2DCoordI removed too (engine/C3DVector.h includes engine/C2DCoordI.h, Ego_r TPI 0xa59e: public long X/Y, size 8).
// Retail: Fable.exe (TLC, VC7.1) @ 0x005066E0, 601 bytes, `ret 10h`. Ego_r.pdb / FableWin.pdb
//   ??0CWorldMap@@QAE@ABVCMainGameComponent@@AAVCWorld@@ABVC2DBoxI@@K@Z.
// Callees: CBaseClassNonCopyable() 0x0099A2F0, malloc 0x00BFEA0E (STLport tree header / vector storage),
//   vector<CMapInfo>(size_type) 0x00515AD0 (the inline CArray constructor calls it), CRegion() 0x006BC410, CRegion(const CRegion&) 0x0051A900,
//   ~CRegion 0x0051A110, CBaseIntelligentPointer() 0x00A01B10, vector<unsigned short>::resize 0x00517900,
//   operator new 0x00BFEA1A, NThingMap::CThingMapManager() 0x005191E0.
// Layout (retail; Ego_r.pdb CWorldMap with 12-byte STLport containers, everything after +0x14 sits lower than the PDB):
//   CBaseClassNonCopyable vptr +0x00, CIDrawWorldMap vptr +0x04, World +0x08, Component +0x0C, PThingMapManager +0x10,
//   LoadedScriptedMapBrushes +0x14, Maps +0x20, Regions +0x2C, RegionTime +0x38, PRegionGraph +0x44,
//   SoundThemesDisabled +0x4C, Granularity +0x50, GranularityShift +0x54, MapPlacementPitch +0x58, Area +0x5C,
//   MapPlacement +0x6C, PlayerPositionInfo +0x78 (13-byte packed entries), HeightChangedAreas +0x84, LoadedMaps +0x90,
//   LoadedRegion +0x9C, LevelWADBank +0xA0, UseLevelWADBank +0xA8, CurrentMapUIDCount +0xAC,
//   DestroyedThemePositions +0xB0, PLevelLoader +0xBC, PCameraRegionParticle +0xC4, PHeroBreathParticle +0xCC,
//   RegionUnloading +0xD4, PassabilityBeingShown +0xD5.
// Shape: the body divides by `1 << granularityShift` (the parameter, CSE'd with the Granularity initialiser, so retail
//   keeps it in ebp across the resize call) and reads the area through C2DBoxI::GetHeight / GetWidth after the copy.
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_OUTOFLINE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_C2DBOXI
#define FABLE_RETAIL_C2DBOXI_GETWIDTH
#define FABLE_RETAIL_C2DBOXI_GETHEIGHT
#define FABLE_RETAIL_CIDRAWWORLDMAP_INLINE_DTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_STLP_PASS22_FLARE_ABI          // the fill of vector<CPlayerPositionInfo>(n) 0x00515720 is __fastcall
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CWORLDMAP_CTOR
#define FABLE_RETAIL_CWORLDMAP_PLAYERPOSITION_PASS27
#define FABLE_RETAIL_CWORLDMAP_PLAYERPOSITION_CTOR
#define FABLE_RETAIL_MAP_VALIDATE
#define FABLE_RETAIL_CTHINGMAP_LAYERINFO
#define FABLE_RETAIL_CREGION
#define FABLE_RETAIL_CREGION_LOADBINARY
#define FABLE_RETAIL_CTHINGMAPMANAGER
#define FABLE_RETAIL_CTHINGMAPMANAGER_CTOR_DTOR
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_SCOPED_PTR_RESET
#define FABLE_RETAIL_CTHINGMAPMANAGER_PLACE_PASS27
#include "fable_compiler.h"
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CBaseClassNonCopyable.h"
#include "engine/CMapInfo.h"
#include "engine/CRegion.h"
#include "engine/CThingMapManager.h"
#include "engine/CWorldMap.h"
namespace std { template <> vector<CMapInfo>::vector(unsigned int __n); }   // 0x00515AD0, declared only

// Fidelity: scaffolding, not retail. STLport's bodies of the three map<CCharString, long> constructors, compiled for size as their homes
//   0x00430022, 0x0043019F and 0x00430345 are; the constructor below still expands them.
#pragma optimize("s", on)
namespace std {
typedef pair<const CCharString, long> SBrushValue;
typedef _Rb_tree<CCharString, SBrushValue, _Select1st<SBrushValue>, less<CCharString>, allocator<SBrushValue> > SBrushTree;
template<> inline _Rb_tree_base<SBrushValue, allocator<SBrushValue> >::_Rb_tree_base(const allocator<SBrushValue>& a) : _M_header(allocator<_Rb_tree_node<SBrushValue> >(), (_Rb_tree_node<SBrushValue>*)0)
{ _M_header._M_data = _M_header.allocate(1); }
template<> inline SBrushTree::_Rb_tree(const less<CCharString>& comp, const allocator<SBrushValue>& a)
    : _Rb_tree_base<SBrushValue, allocator<SBrushValue> >(a), _M_node_count(0), _M_key_compare(comp) { _M_empty_initialize(); }
template<> inline map<CCharString, long>::map() : _M_t(less<CCharString>(), allocator<SBrushValue>()) { }
}
#pragma optimize("", on)

CWorldMap::CWorldMap(const CMainGameComponent& component, CWorld& world, const C2DBoxI& area, unsigned long granularityShift)
    : World(world), Component(component), Maps(1), Regions(1),
      Granularity(1 << granularityShift), GranularityShift(granularityShift), PlayerPositionInfo(4),
      LoadedRegion(0), UseLevelWADBank(false), CurrentMapUIDCount(1), RegionUnloading(false), PassabilityBeingShown(false)
{
    Area = area;
    MapPlacement.resize((Area.GetHeight() / (1 << granularityShift)) * (Area.GetWidth() / (1 << granularityShift)), 0);
    MapPlacementPitch = Area.GetWidth() / (1 << granularityShift);
    PThingMapManager.reset(new NThingMap::CThingMapManager());
    SoundThemesDisabled = true;
}
