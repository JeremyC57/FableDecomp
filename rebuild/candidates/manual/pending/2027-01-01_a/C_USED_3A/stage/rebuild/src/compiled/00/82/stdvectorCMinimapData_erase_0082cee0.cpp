// std::vector<CMinimapData>::erase(iterator first, iterator last) -- STLport range erase: assign the tail [last, finish) down onto first through the out-of-line __copy, destroy each vacated element, set finish to the copy's end, return first
// Leaf: ?erase@?$vector@VCMinimapData@@V?$allocator@VCMinimapData@@@std@@@std@@QAEPAVCMinimapData@@PAV3@0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0082CEE0, 76 bytes, thiscall, `ret 8`, returns first.
// Identity (proven): only external caller CMiniMapDisplay::InitialiseOnRegionLoad 0x0082BA00 (landed) erases [begin, end) of this+0x44 = Ego_r.pdb CMiniMapDisplay::MinimapList (vector<CMinimapData>, PDB +84 less the retail STLport shrink); destructor callee 0x00642A60 is bound ??1CMinimapData@@QAE@XZ; 60-byte stride = CMinimapData with 12-byte vectors.
// Callees: std::__copy<CMinimapData*> 0x0082CD00 (landed as the 60-byte record __copy), CMinimapData::~CMinimapData 0x00642A60.
// Shape (family K020, representative 0x00749280): STLport 4.6 `pointer __i = __copy_ptrs(__last, _M_finish, __first,
//   _TrivialAss()); _Destroy(__i, _M_finish); _M_finish = __i; return __first;` -- __copy is the /Gr `__fastcall` out-of-line
//   template (last in ecx, finish in edx; first, the tag reference in a dead argument slot and `(ptrdiff_t*)0` on the stack),
//   then the __destroy_aux loop of direct destructor calls (0x3C-byte stride). The landed H009 erase 0x00AD7C20 model.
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
#define FABLE_RETAIL_CSURFACE_ASSIGN
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#include "stlport/fable_containers.h"
#include "engine/CTexture.h"
#include "engine/CSurface.h"
#include "engine/CMinimapData.h"                         // Ego_r.pdb 68 bytes; retail 60 (two 12-byte STLport vectors)
template std::vector<CMinimapData>::iterator std::vector<CMinimapData>::erase(std::vector<CMinimapData>::iterator, std::vector<CMinimapData>::iterator);
