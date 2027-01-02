// std::__default_constructed_aux<CObjectAugmentationSoundSet>(CObjectAugmentationSoundSet*, const __false_type&) -- STLport: `return _Tp();`, the constructor expanded in the result
// Leaf: ??$__default_constructed_aux@VCObjectAugmentationSoundSet@@@std@@YI?AVCObjectAugmentationSoundSet@@PAV1@ABU__false_type@0@@Z
// Flags: /O2 /Oy /W3 /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x007688E0, 34 bytes, fastcall, `ret 4`; no caller and no stored address in Fable.exe.
// Name: descriptive (no PDB has STLport). fastcall with a class as result: the place of the result in ecx, the null pointer in edx, the tag on the stack. Neither is read. The landed pairs
//   0x00A606C0 / 0x00A60860 and 0x005BB32E / 0x005BB9E4 are the same two helpers, made for operator[] of a map; here it is map<EObjectAugmentationType, CObjectAugmentationSoundSet>
//   0x0076AFF0. It was named as the copy constructor of the class before, but nothing is copied.
// Callee: CCharString::CCharString(const char*, long) 0x0099EBF0 with the empty text 0x0122D70E.
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_PASS22_LIP_SYNC_SAMPLE_READ   // STLport's __default_constructed in fable_map.h
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_COBJECTAUGMENTATIONSOUNDSET_CTOR_INLINE
#define FABLE_RETAIL_COBJECTAUGMENTATIONSOUNDSET_IMPLICIT_COPY
#define FABLE_RETAIL_COBJECTAUGMENTATIONSOUNDSET_IMPLICIT_DTOR
#include "engine/CObjectAugmentationSoundSet.h"
#include "stlport/fable_map.h"

template CObjectAugmentationSoundSet std::__default_constructed_aux<CObjectAugmentationSoundSet>(CObjectAugmentationSoundSet*, const std::__false_type&);
