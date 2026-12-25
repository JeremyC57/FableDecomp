// std::__default_constructed_aux<CEnginePrimitiveHandle>(CEnginePrimitiveHandle*, const __false_type&) -- STLport's default value of a type that is no integer: `return CEnginePrimitiveHandle();`
// Leaf: ??$__default_constructed_aux@VCEnginePrimitiveHandle@@@std@@YI?AVCEnginePrimitiveHandle@@PAV1@ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005BB32E, 24 bytes, __fastcall (/Gr): ecx is the hidden result, eax returns it, the null pointer in edx is not read, the tag is on the stack (`ret 4`).
//   A COMDAT of the CTCInventoryClothing object, beside map<long, CEnginePrimitiveHandle>::operator[] 0x005BBFD6, which expands it.
// Name: STLport 4.6 type_traits.h, called by __default_constructed 0x005BB9E4; as the landed pair 0x00A606C0 / 0x00A60860 of map<.., CChecksumCacheFile::CEntry>. No PDB has the name: their STL is another one.
//   The row stood under a constructor of the handle with a long argument, which no PDB has; the unused argument is the tag.
// Callee: CBaseClass::CBaseClass 0x0099A2D0; the class table is 0x0122F598.
// TU: size-optimised (`and [m],0`); the handle's own inline functions are speed code, as in the row 0x005BBFD6.
// Flags: /O2 /Oy /W3 /Gr
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_PASS22_LIP_SYNC_SAMPLE_READ   // STLport's __default_constructed_aux in fable_map.h
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_MORPHING_SPRITE_DRAW_PASS29   // the constructor expanded in place (the size mode would call it), as retail does
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#pragma optimize("t",on)
#include "engine/CEnginePrimitiveHandle.h"
#pragma optimize("s",on)
#include "stlport/fable_map.h"
template CEnginePrimitiveHandle std::__default_constructed_aux<CEnginePrimitiveHandle>(CEnginePrimitiveHandle*, const std::__false_type&);
