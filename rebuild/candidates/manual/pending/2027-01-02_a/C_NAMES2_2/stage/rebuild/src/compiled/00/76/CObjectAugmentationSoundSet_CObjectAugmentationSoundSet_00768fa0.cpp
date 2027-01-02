// std::__default_constructed<CObjectAugmentationSoundSet>(CObjectAugmentationSoundSet*) -- STLport: the call of __default_constructed_aux, expanded
// Leaf: ??$__default_constructed@VCObjectAugmentationSoundSet@@@std@@YI?AVCObjectAugmentationSoundSet@@PAV1@@Z
// Flags: /O2 /Oy /W3 /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x00768FA0, 32 bytes, fastcall; no caller and no stored address in Fable.exe.
// Name: descriptive (no PDB has STLport). fastcall with a class as result: the place of the result in ecx, the null pointer in edx, which is not read. The constructor of the class, whose name
//   this address had before, is 0x00765CC0; the bytes are the same. See 0x007688E0.
// Callee: CCharString::CCharString(const char*, long) 0x0099EBF0 with the empty text 0x0122D70E.
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_PASS22_LIP_SYNC_SAMPLE_READ   // STLport's __default_constructed in fable_map.h
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_COBJECTAUGMENTATIONSOUNDSET_CTOR_INLINE
#define FABLE_RETAIL_COBJECTAUGMENTATIONSOUNDSET_IMPLICIT_COPY
#define FABLE_RETAIL_COBJECTAUGMENTATIONSOUNDSET_IMPLICIT_DTOR
#include "engine/CObjectAugmentationSoundSet.h"
#include "stlport/fable_map.h"

template CObjectAugmentationSoundSet std::__default_constructed<CObjectAugmentationSoundSet>(CObjectAugmentationSoundSet*);
