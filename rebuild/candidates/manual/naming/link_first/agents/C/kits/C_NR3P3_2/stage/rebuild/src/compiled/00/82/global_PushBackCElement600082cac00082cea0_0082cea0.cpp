// std::vector<CMinimapData>::push_back(const CMinimapData&) -- placement-copy at `last` when there is room (60-byte elements, copy ctor @ 0x0082CAC0), else _M_insert_overflow @ 0x0082CD80
// Leaf: ?push_back@?$vector@VCMinimapData@@V?$allocator@VCMinimapData@@@std@@@std@@QAEXABVCMinimapData@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0082CEA0, oracle length 59 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; mov esi,ecx ; mov ecx,[esi+4] ; cmp ecx,[esi+8] ; je G ; test ecx,ecx ; je S ; mov eax,[esp+8] ; push eax ; call CMinimapData::CMinimapData(const CMinimapData&) ; S: add dword ptr [esi+4],0x3c ; pop esi ; ret 4 ; G: mov eax,[esp+8] ; push 1 ; push 1 ; lea edx,[esp+10h] ; push edx ; push eax ; push ecx ; mov ecx,esi ; call _M_insert_overflow ; pop esi ; ret 4
// STLport 4.6 push_back(const value_type&): with room left the element is copy-constructed in place at `last` (placement new, hence the null test)
// through CMinimapData's implicit copy constructor 0x0082CAC0 and `last` advances; when full, _M_insert_overflow 0x0082CD80 is called for one element
// at the end. Its third argument is a reference to an empty __false_type: the 1-byte temporary has its home in the dead argument slot, whose address is
// what Fable.exe pushes.
#define FABLE_RETAIL_CMINIMAPDATA_DTOR_DECL
#define FABLE_RETAIL_MINIMAP_THEME_GRID_PASS31
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_GETWORLD
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CMAINGAMECOMPONENT_SMART_POINTER_ACCESSORS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_CSURFACE
#define FABLE_RETAIL_CSURFACE_TEXTUREMIPMAP
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY
#include "stlport/fable_containers.h"
#include "engine/CTexture.h"
#include "engine/CSurface.h"
#include "engine/CMinimapData.h"

extern template void std::vector<CMinimapData>::_M_insert_overflow(CMinimapData*, const CMinimapData&, const std::__false_type&, unsigned int, bool);   // 0x0082CD80
template void std::vector<CMinimapData>::push_back(const CMinimapData&);
