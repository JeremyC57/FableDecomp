// std::__copy<CMapInfo*, CMapInfo*, int>(first, last, result, const random_access_iterator_tag&, int*) -- assign [first, last) onto
//   result (72-byte CMapInfo elements, operator= @ 0x00513BF0)
// Leaf: ??$__copy@PAVCMapInfo@@PAV1@H@std@@YIPAVCMapInfo@@PAV1@00ABUrandom_access_iterator_tag@0@PAH@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005150E0, __fastcall.
// wfr3 C04 (u19): was the stand-in free function ?Copy_CElement72_00513bf0_005150e0@@ over a local 72-byte element model. Identity:
//   the element assignment 0x00513BF0 is Ego_r.pdb ??4CMapInfo@@QAEAAV0@ABV0@@Z (the landed 0x00513BF0 self) and this function's std
//   spelling is the one the landed caller 0x0051B770 already binds (tracker spelling of 0x005150E0). Shape: the header's STLport
//   random-access __copy, explicitly instantiated, as the landed 0x00566780. CCountedPointer<CMap>::ReleaseData (0x0050D240)
//   with the RELEASEDATA body of its landed explicit instantiation 0x0050D240: the default body's copy read NEQ there (probe 1).
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA   // ReleaseData<CMap>: the body of its landed explicit instantiation 0x0050D240
#include "stlport/fable_containers.h"
#define FABLE_RETAIL_CMAPINFO_LOADBINARY
#include "engine/CMapInfo.h"
template CMapInfo* std::__copy<CMapInfo*, CMapInfo*, int>(CMapInfo*, CMapInfo*, CMapInfo*, std::random_access_iterator_tag const&, int*);
