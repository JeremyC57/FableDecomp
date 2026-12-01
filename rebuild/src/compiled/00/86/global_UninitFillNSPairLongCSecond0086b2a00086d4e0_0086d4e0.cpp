// std::__uninitialized_fill_n<CRandomAppearanceMorph::CMorphSet::CMeshTextureSet*, unsigned int, ..>(first, n, x, __false_type) --
//   placement-copy n copies of x from first (16-byte {MeshIndex, TextureMorphs} elements; the CArray copy calls
//   vector<CMorphSetTextureMorph>'s copy ctor @ 0x0086B2A0), return the advanced pointer
// Leaf: ??$__uninitialized_fill_n@PAVCMeshTextureSet@CMorphSet@CRandomAppearanceMorph@@IV123@@std@@YIPAVCMeshTextureSet@CMorphSet@CRandomAppearanceMorph@@PAV123@IABV123@ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0086D4E0, 50 bytes, __fastcall (first in ecx, n in edx; the value reference and the
//   dead __false_type tag on the stack, `ret 8`).
// Retail shape: test edx,edx ; push esi ; mov esi,ecx ; jbe E ; push ebx ; mov ebx,[value] ; push edi ; mov edi,edx ; L: test esi,esi ;
//   je S ; mov eax,[ebx] ; lea ecx,[ebx+4] ; push ecx ; lea ecx,[esi+4] ; mov [esi],eax ; call vector(const vector&) ; S: add esi,0x10 ;
//   dec edi ; jne L ; pop edi ; pop ebx ; E: mov eax,esi ; pop esi ; ret 8
// wfr3 C01 (u26, with 0x0086D4A0): was the stand-in free function ?UninitFillN_SPairLongCSecond_0086b2a0_0086d4e0@@... over a local
//   {long, CSecond} pair. Identity: the element is engine/CRandomAppearanceMorph.h's CMorphSet::CMeshTextureSet (Ego_r.pdb: MeshIndex
//   +0, TextureMorphs CArray<CMorphSetTextureMorph> +4; 16 bytes), the fill partner of the vector<CMeshTextureSet> growth code
//   (push_back 0x0086E7C0, __uninitialized_copy 0x0086D4A0); its implicit copy calls the CArray copy, whose base
//   vector<CMorphSetTextureMorph> copy ctor 0x0086B2A0 is FableWin.pdb ??0?$vector@VCMorphSetTextureMorph@...@std@@QAE@ABV01@@Z (the
//   landed 0x0086B2A0 self). Shape: the header's STLport __uninitialized_fill_n, the out-of-line __fastcall COMDAT form
//   (FABLE_STLP_OUTOFLINE_UNINIT_FILL_N), explicitly instantiated; the vector copy ctor kept out of line by a declaration-only explicit
//   specialization.
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#include "stlport/fable_containers.h"
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#define FABLE_RETAIL_CDEFSTRINGTABLE
#include "engine/CArray.h"
#include "engine/CRandomAppearanceMorph.h"
typedef CRandomAppearanceMorph::CMorphSet::CMorphSetTextureMorph CMorphSetTextureMorph_t;
typedef CRandomAppearanceMorph::CMorphSet::CMeshTextureSet CMeshTextureSet_t;
template<> std::vector<CMorphSetTextureMorph_t>::vector(const std::vector<CMorphSetTextureMorph_t>& x);   // 0x0086B2A0
template CMeshTextureSet_t* __fastcall std::__uninitialized_fill_n<CMeshTextureSet_t*, unsigned int, CMeshTextureSet_t>(CMeshTextureSet_t*, unsigned int, const CMeshTextureSet_t&, const std::__false_type&);
