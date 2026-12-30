// std::__uninitialized_copy over CTCSkeletalMorph::CSkeletalMorph { long ID; CCharString Name; float Strength; } (12 bytes)
// Leaf: ??$__uninitialized_copy@PBVCSkeletalMorph@CTCSkeletalMorph@@PAV12@@std@@YIPAVCSkeletalMorph@CTCSkeletalMorph@@PBV12@0PAV12@ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00786E40, length 60 bytes, `ret 8`.
// Callees: CCharString::CCharString(const CCharString&) @ 0x0099EC30, inside the expanded element copy.
// Name: the STLport 4.6 form of this body on its real element types (no PDB name set lists this instance).
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCSKELETALMORPH_ELEMENT
#include "engine/CTCSkeletalMorph.h"

template CTCSkeletalMorph::CSkeletalMorph* FABLE_FASTCALL std::__uninitialized_copy(const CTCSkeletalMorph::CSkeletalMorph*, const CTCSkeletalMorph::CSkeletalMorph*,
    CTCSkeletalMorph::CSkeletalMorph*, const std::__false_type&);
