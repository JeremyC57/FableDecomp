// _global::ForEach_AddHelperPointName_00a72ee0(const SHelperPoint* first, const SHelperPoint* last, CAddName f) -- for_each over CPhysicsMesh helper points: push_back each record's name into the functor's CCharString vector, return the functor
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A72EE0, length 96 bytes (`ret 8`).
// Identity: catalog `_Move<std::_List_const_iterator<...CAnimSet...>*, std::_Temp_iterator<...> >` is propagated. The landed caller
//   CPhysicsMesh::GetAllHelperPointNames 0x00A6D050 declares this SGI `for_each<const SHelperPoint*, CAddName>` (`__fastcall`: the functor
//   result's hidden pointer in ecx, first in edx, last and the by-value functor on the stack); the records are
//   20-byte pair<CCharString, C3DHelperPoint> entries (0x14 stride).
// Callees: CCharString::CCharString(const CCharString&) 0x0099EC30, STLport vector<CCharString>::_M_insert_overflow 0x00433530.
// Shape: the functor body is the inlined STLport `push_back`: placement copy at the finish pointer when there is room
//   (null-tested), else `_M_insert_overflow(finish, x, __false_type(), 1, true)` whose empty tag temporary is homed in
//   the dead functor argument slot (`lea eax,[esp+20h]`); the functor's vector pointer stays in edi and is stored
//   through the hidden result pointer on both exits.
// Name fix (NF208, 2026-11-20, FP-VECTORINSERT q6332 / q6341): the row-local CCharString / __false_type / CCharStringVector stand-ins
//   are replaced by fable_string.h and the STLport vector<CCharString> of stlport/fable_containers.h, so push_back's overflow call
//   binds the STLport protected spelling of 0x00433530 (?_M_insert_overflow@?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@
//   @std@@IAE...) instead of ?_M_insert_overflow@CCharStringVector@@... . The overflow stays declaration-only
//   (FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY), as the matched HEAD row had it; the header-less record / functor stand-ins stay.
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/00509a20/respell/00a72ee0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??$for_each@PBU?$pair@VCCharString@@VC3DHelperPoint@@@std@@V?$CPairToSingleFirst@V?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@@@@std@@YI?AV?$CPairToSingleFirst@V?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@@@PBU?$pair@VCCharString@@VC3DHelperPoint@@@0@0V1@@Z
// Flags: /Gr /O2 /Oy /W3
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_CSYMBOLMAP_SLONGMAP
#define FABLE_RETAIL_CPHYSICSMESH_NAVIGATION
#define FABLE_RETAIL_PHYSICS_MESH_FILE_MAPS_PASS29
#define FABLE_RETAIL_C3DHELPERPOINT_LAYOUT_PASS27
#define FABLE_RETAIL_CCHARSTRING_SUBSTRING
#define FABLE_RETAIL_CCHARSTRING_STARTSWITH
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_NAVIGATION_MESH_HELPER_CALLERS_PASS31
#define FABLE_RETAIL_CPAIR_TO_SINGLE_FIRST_PASS33
#include "engine/CPhysicsMesh.h"
namespace std {
template<class I,class Function> Function __fastcall for_each(I first,I last,Function function)
{
    for (;first != last;++first)
        function(*first);
    return function;
}
typedef const pair<CCharString,C3DHelperPoint>* HelperIterator;
typedef CPairToSingleFirst<vector<CCharString> > NameCollector;
template NameCollector __fastcall for_each(HelperIterator,HelperIterator,NameCollector);
}
