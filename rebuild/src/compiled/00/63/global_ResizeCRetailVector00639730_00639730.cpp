// public: void __thiscall std::vector<class NThingMap::CThingMap *, class std::allocator<class NThingMap::CThingMap *>>::resize(unsigned int, class NThingMap::CThingMap *const &)
// Leaf: ?resize@?$vector@PAVCThingMap@NThingMap@@V?$allocator@PAVCThingMap@NThingMap@@@std@@@std@@QAEXIABQAVCThingMap@NThingMap@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00639730; RELOCATION_MATCH, and the COMDAT is identical (bytes, relocation names) to the caller's copy.
// Identity (LF22, LF22_TINST_A1; best evidence, one source): the retail caller 0x006384B0 (NThingMap::CThingMapManager::GetAllActiveThingMapsInArea) binds this address under
//   exactly this spelling (census) and emits a pick-any copy of it that is byte-identical to this function; no PDB name
//   set lists this instance (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ?Resize_CRetailVector_00639730@CRetailVector_00639730@@QAEXKABJ@Z.
// Model: the caller 0x006384B0's own declarations (its directives, forward declarations and type definitions, no function bodies) and one
//   explicit instantiation of the member (FZ2 template-instance generator, LF22 kit tool; generated at 6a7ea7844d).
#define FABLE_RETAIL_MAP_VALIDATE
#define FABLE_RETAIL_CTHINGMAPMANAGER_GETALLACTIVETHINGMAPSINAREA
#define FABLE_RETAIL_C2DBOXI_OVERLAPPING
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_FILL_NOINLINE
#define FABLE_RETAIL_STLP_ORIGINAL_COPY_TRIVIAL_BACKWARD_PASS22
#define FABLE_RETAIL_STLP_ORIGINAL_TRUE_UNINIT_COPY_PASS22
#define FABLE_RETAIL_CTHINGMAPMANAGER_PLACE_PASS27
#define FABLE_RETAIL_CTHINGMAPMANAGER
#include "rebuild_abi.h"
#include <stdlib.h>
#include "engine/CThingMapManager.h"
inline const C2DBoxI& NThingMap::CThingMap::GetArea() const { return Area; }
inline bool C2DBoxI::Overlapping(const C2DBoxI& other) const
{
    return abs((TLX + (BRX - TLX) / 2) - (other.TLX + (other.BRX - other.TLX) / 2)) <= (BRX - TLX) / 2 + (other.BRX - other.TLX) / 2
        && abs((TLY + (BRY - TLY) / 2) - (other.TLY + (other.BRY - other.TLY) / 2)) <= (BRY - TLY) / 2 + (other.BRY - other.TLY) / 2;
}
template void std::vector<NThingMap::CThingMap *, std::allocator<NThingMap::CThingMap *> >::resize(unsigned int, NThingMap::CThingMap *const &);
