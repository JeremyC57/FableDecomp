// std::vector<CMinimapData>::push_back(const CMinimapData*) -- placement-copy at `last` when there is room (60-byte elements, copy ctor @ 0x0082CAC0), else InsertGrow @ 0x0082CD80
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0082CEA0, oracle length 59 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; mov esi,ecx ; mov ecx,[esi+4] ; cmp ecx,[esi+8] ; je G ; test ecx,ecx ; je S ; mov eax,[esp+8] ; push eax ; call CMinimapData::CMinimapData(const CMinimapData&) ; S: add dword ptr [esi+4],0x3c ; pop esi ; ret 4 ; G: mov eax,[esp+8] ; push 1 ; push 1 ; lea edx,[esp+10h] ; push edx ; push eax ; push ecx ; mov ecx,esi ; call InsertGrow ; pop esi ; ret 4
// Retail vector push_back for 60-byte elements {first, last, end}: with spare capacity the element
// is copy-constructed in place at `last` (placement new, hence the null test) through the
// out-of-line copy constructor @ 0x0082CAC0 and `last` advances; when full, the reallocating
// insert @ 0x0082CD80 is called for one element with `noTail` set. Its third argument is a
// const reference to an empty tag object (Dinkumware-style iterator category): the compiler homes
// that 1-byte temporary in this function's dead argument slot, which is the address retail pushes.
// The element type is named from the copy constructor's label when unique. One of 17 bodies.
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

template void std::vector<CMinimapData>::push_back(const CMinimapData&);
