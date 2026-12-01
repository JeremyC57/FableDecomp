// std::__uninitialized_copy<CRandomAppearanceMorph::CMorphSet::CMeshTextureSet*, ..>(first, last, result, __false_type) -- placement-copy
//   [first, last) to result (16-byte {MeshIndex, TextureMorphs} elements; the CArray copy calls vector<CMorphSetTextureMorph>'s copy
//   ctor @ 0x0086B2A0), return the advanced result
// Leaf: ??$__uninitialized_copy@PAVCMeshTextureSet@CMorphSet@CRandomAppearanceMorph@@PAV123@@std@@YIPAVCMeshTextureSet@CMorphSet@CRandomAppearanceMorph@@PAV123@00ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0086D4A0, 54 bytes, __fastcall (first in ecx, last in edx; result and the dead tag on the
//   stack, `ret 8`).
// Retail shape: push ebx ; push esi ; mov ebx,edx ; mov esi,ecx ; cmp esi,ebx ; push edi ; mov edi,[result] ; je E ; L: test edi,edi ;
//   je S ; mov eax,[esi] ; lea ecx,[esi+4] ; push ecx ; lea ecx,[edi+4] ; mov [edi],eax ; call vector(const vector&) ; S: add esi,0x10 ;
//   add edi,0x10 ; cmp esi,ebx ; jne L ; E: mov eax,edi ; pop edi ; pop esi ; pop ebx ; ret 8
// wfr3 C01 (u26): was the stand-in free function ?UninitCopy_SPairLongCSecond_0086b2a0_0086d4a0@@... over a local {long, CSecond} pair.
//   Identity: the element is engine/CRandomAppearanceMorph.h's CMorphSet::CMeshTextureSet (Ego_r.pdb: MeshIndex +0, TextureMorphs
//   CArray<CMorphSetTextureMorph> +4; 16 bytes); its implicit copy calls the CArray copy, whose base vector<CMorphSetTextureMorph> copy
//   ctor 0x0086B2A0 is FableWin.pdb ??0?$vector@VCMorphSetTextureMorph@CMorphSet@CRandomAppearanceMorph@@...@std@@QAE@ABV01@@Z (the
//   landed 0x0086B2A0 self); this helper's std spelling is the one the landed push_back<CMeshTextureSet> 0x0086E7C0 binds (tracker
//   spelling of 0x0086D4A0). Shape: the header's STLport __uninitialized_copy, the out-of-line __fastcall COMDAT form
//   (FABLE_STLP_OUTOFLINE_UNINIT_COPY), explicitly instantiated; the vector copy ctor kept out of line by a declaration-only explicit
//   specialization.
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#include "stlport/fable_containers.h"
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#define FABLE_RETAIL_CDEFSTRINGTABLE
#include "engine/CArray.h"
#include "engine/CRandomAppearanceMorph.h"
typedef CRandomAppearanceMorph::CMorphSet::CMorphSetTextureMorph CMorphSetTextureMorph_t;
typedef CRandomAppearanceMorph::CMorphSet::CMeshTextureSet CMeshTextureSet_t;
template<> std::vector<CMorphSetTextureMorph_t>::vector(const std::vector<CMorphSetTextureMorph_t>& x);   // 0x0086B2A0
template CMeshTextureSet_t* __fastcall std::__uninitialized_copy<CMeshTextureSet_t*, CMeshTextureSet_t*>(CMeshTextureSet_t*, CMeshTextureSet_t*, CMeshTextureSet_t*, const std::__false_type&);
