// back_insert_iterator<vector<CDefPointer<const CThingBaseDef> > >::operator=(const CDefPointer<const CThingBaseDef>& value) -- STLport back inserter of the hero-morph tattoo defs: push_back the def pointer (in place with an add-ref, or through the out-of-line growth path) and return the iterator
// Leaf: ??4?$back_insert_iterator@V?$vector@V?$CDefPointer@$$CBVCThingBaseDef@@@@V?$allocator@V?$CDefPointer@$$CBVCThingBaseDef@@@@@std@@@std@@@std@@QAEAAV01@ABV?$CDefPointer@$$CBVCThingBaseDef@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00721D30, 68 bytes, `ret 4`.
// Label correction: the catalog "Vector_Push_RefCounted" is descriptive; the body is STLport
//   `back_insert_iterator::operator=(const value_type& v) { container->push_back(v); return *this; }` over the
//   CTCHeroMorph Tattoos vector (the inline copy of 0x00721F70 `__copy` uses the same push_back).
// Callee: vector::_M_insert_overflow(pos, x, const __false_type&, fill_len, atend) @ 0x005B3275 (thiscall, `ret 14h`;
//   catalog "Tattoo_ReallocateAndCopy").
// Shape: STLport push_back: `if (_M_finish != _M_end_of_storage) { _Construct(_M_finish, x); ++_M_finish; } else
//   _M_insert_overflow(_M_finish, x, __false_type(), 1, true);` -- the construct is the CDefPointer copy
//   constructor behind the placement-new null test, the increment a memory `add [ecx+4],4`, and the empty tag
//   temporary sits on the (live) value argument slot (`lea edx,[esp+10h]`).
// B_SH_TATTOO (2026-12-22): renamed to back_insert_iterator<vector<CDefPointer<const CThingBaseDef> > >::operator= and compiled from the shared STLport header as an explicit instantiation; the row-local models the notes above mention are gone.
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

template std::back_insert_iterator<std::vector<CDefPointer<const CThingBaseDef> > >& std::back_insert_iterator<std::vector<CDefPointer<const CThingBaseDef> > >::operator=(const CDefPointer<const CThingBaseDef>&);
