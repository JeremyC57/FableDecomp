// _global::__copy(const CDefPointer<const CThingBaseDef>* first, const CDefPointer<const CThingBaseDef>* last, back_insert_iterator result, const random_access_iterator_tag&, int*) -- STLport random-access copy of tattoo def pointers into a back inserter: push_back each def (add-ref'd in place, or through the growth path), return the inserter
// Leaf: ??$__copy@PBV?$CDefPointer@$$CBVCThingBaseDef@@@@V?$back_insert_iterator@V?$vector@V?$CDefPointer@$$CBVCThingBaseDef@@@@V?$allocator@V?$CDefPointer@$$CBVCThingBaseDef@@@@@std@@@std@@@std@@H@std@@YI?AV?$back_insert_iterator@V?$vector@V?$CDefPointer@$$CBVCThingBaseDef@@@@V?$allocator@V?$CDefPointer@$$CBVCThingBaseDef@@@@@std@@@std@@@0@PBV?$CDefPointer@$$CBVCThingBaseDef@@@@0V10@ABUrandom_access_iterator_tag@0@PAH@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00721F70, 111 bytes (112 with padding), `ret 10h`.
// Label correction: the catalog "Tattoo_CopyToVector" is descriptive; the body is STLport `__copy(first, last, result,
//   const random_access_iterator_tag&, _Distance*)` instantiated for CDefPointer<const CThingBaseDef> into a
//   back_insert_iterator<vector<...> > (callers 0x0071DE75 Tattoo_ApplyChanges, 0x00722056, 0x007220A6, 0x007682F2).
// Callee: vector::_M_insert_overflow(pos, x, const __false_type&, fill_len, atend) @ 0x005B3275 (thiscall, `ret 14h`).
// Convention: /Gr (link-time __fastcall) returning the inserter by value: back_insert_iterator has a user constructor,
//   so it comes back through the hidden pointer in ecx (ebp); first in edx, then last, the 4-byte inserter by value,
//   the tag reference and the null distance pointer on the stack.
// Shape: `for (n = last - first; n > 0; --n) { *result = *first; ++first; ++result; } return result;` with the
//   inserter's operator= / push_back inlined (as 0x00721D30): the container stays in edi, the down-counter in ebx,
//   the growth call's empty tag on the inserter's argument slot; the n <= 0 exit copies the inserter straight from
//   its slot.
#define FABLE_RETAIL_STLP_BACK_INSERTER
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

typedef std::back_insert_iterator<std::vector<CDefPointer<const CThingBaseDef> > > TThingDefInserter;
template TThingDefInserter FABLE_FASTCALL std::__copy(const CDefPointer<const CThingBaseDef>* first, const CDefPointer<const CThingBaseDef>* last, TThingDefInserter result, const std::random_access_iterator_tag&, int*);
