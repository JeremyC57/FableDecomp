// vector<CDefPointer<const CThingBaseDef> >::clear() -- STLport clear of the hero-morph tattoo vector: erase(begin(), end()) -- copy the (empty) tail down, release every def pointer, reset the finish pointer
// Leaf: ?clear@?$vector@V?$CDefPointer@$$CBVCThingBaseDef@@@@V?$allocator@V?$CDefPointer@$$CBVCThingBaseDef@@@@@std@@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00721600, 49 bytes (64 with padding), plain `ret`.
// Label correction: the catalog "Vector_Erase_MoveNext" is descriptive; the body is STLport `clear() { erase(begin(),
//   end()); }` with `erase(first, last) { pointer i = __copy_ptrs(last, _M_finish, first, _TrivialAss());
//   _Destroy(i, _M_finish); _M_finish = i; return first; }` inlined; its caller is CTCHeroMorph::AddTattoo (landed
//   0x0071DA70, call site 0x0071DAD2) on the Tattoos member.
// Callees: __copy(first, last, result, const random_access_iterator_tag&, int*) @ 0x0071FA60 and __destroy_aux(first,
//   last, const __false_type&) @ 0x005B26E9 (both __fastcall).
// Shape: one `push ecx` frame word whose high byte homes both empty tag temporaries (`lea edx,[esp+0Fh]`,
//   `lea eax,[esp+0Bh]`); the copied-to pointer is kept in edi for the final _M_finish store.
// B_SH_TATTOO (2026-12-22): renamed to vector<CDefPointer<const CThingBaseDef> >::clear and compiled from the shared STLport header as an explicit instantiation; the row-local models the notes above mention are gone.
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22
#define FABLE_RETAIL_QUICK_MENU_PAIR_ALLOCATE_PASS27
#define FABLE_RETAIL_STLP_DESTROY_FASTCALL
#define FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26
#define FABLE_RETAIL_STLP_PASS22_FLARE_ABI
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_RESERVE_ALLOCATE_AND_COPY
#define FABLE_RETAIL_STLP_VECTOR_RESERVE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_COPY
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#define FABLE_RETAIL_STLP_VECTOR_ERASE_NOINLINE
#define FABLE_RETAIL_QUICK_MENU_PAIR_CONSTRUCT_PASS27
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CTATTOODEF
#define FABLE_RETAIL_CTATTOODEF_TYPENAME
#define FABLE_RETAIL_CTATTOODEF_MEMBERS
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_CTCHEROMORPH
#define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE
#define FABLE_RETAIL_HERO_MORPH_SERIALISE_PASS29
#define FABLE_RETAIL_CTCHEROMORPH_TATTOO_CHANGE_MEMBERS
#define FABLE_RETAIL_CTCHEROMORPH_ADDTATTOO
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_CTHINGBASEDEF_SIZE_BODY
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CTATTOODEF_SIZE_BODY
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#include "fable_compiler.h"
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThingBaseDef.h"
#include "engine/CTattooDef.h"
#include "engine/CGameDefinitionManager.h"
#include "stlport/fable_map.h"
#include "engine/CThing.h"
#include "engine/CWorld.h"
#include "engine/CTCHeroMorph.h"
#include "engine/CTCHeroMorph_SerialiseOwners.h"

template void std::vector<CDefPointer<const CThingBaseDef> >::clear();
