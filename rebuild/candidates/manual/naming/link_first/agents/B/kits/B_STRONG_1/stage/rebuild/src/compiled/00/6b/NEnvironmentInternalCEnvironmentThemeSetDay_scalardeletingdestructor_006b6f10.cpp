// NEnvironmentInternal::CEnvironmentThemeSetDay::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated deleting destructor: the inline destructor destroys the CBlendedEnvironmentTheme range of its vector through the out-of-line __destroy_aux and frees the storage, then the object is freed when bit 0 of the flags is set
// Leaf: ??_GCEnvironmentThemeSetDay@NEnvironmentInternal@@QAEPAXI@Z
// Plan phase 3 (2026-11-04), CArray wave: the local CArray (an empty public std::vector<T>) and its STLport stand-ins replaced by the shared engine/CArray.h (Lionhead's array: a public STLport 4.6 vector<T>, 12 bytes, no fields of its own). STLport algorithm / construct helpers and placement new come from the header's model (<new>).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006B6F10, 55 bytes (+ int3 padding to 64), thiscall `ret 4`, returns this.
// Identity (proven): NEnvironmentInternal::CEnvironmentThemeSetDay::`scalar deleting destructor'; evidence: its callee 0x006B67A0 is the landed __destroy_aux<CBlendedEnvironmentTheme*> (0x1F4-byte elements, Ego_r.pdb layout); 0x006B6FF0, the __destroy_aux over 12-byte elements that runs the same inline vector destructor per element, is __destroy_aux<CEnvironmentThemeSetDay*> (Ego_r.pdb: CEnvironmentThemeSetDay is one CArray<NEnvironmentInternal::CBlendedEnvironmentTheme> Themes; CEnvironmentThemeResourcePallette::DaySets is CArray<CEnvironmentThemeSetDay>; FableWin.pdb names CArray<NEnvironmentInternal::CEnvironmentThemeSetDay>), and its explicit `p->~CEnvironmentThemeSetDay()` is what emits this COMDAT
// Label: the manifest's "`scalar_deleting_destructor'" is propagated (family H064: six deleting destructors that differ only in the
//   __destroy_aux they call; retail has no identical-code folding, so each address is one class's COMDAT). No call or
//   data reference reaches this address: VC7.1 emits the ??_G COMDAT for every `delete p` and explicit `p->~T()` of a
//   class with a destructor (checked with a two-line probe), inlines it at the site, and the retail link kept it.
// Callees: std::__destroy_aux<NEnvironmentInternal::CBlendedEnvironmentTheme*> @ 0x006B67A0 (`__fastcall` first/last, the empty __false_type tag by reference,
//   homed on the flags argument's slot: `lea eax,[esp+8]`), free 0x00BFEA14 (the null-tested
//   ~_Vector_base deallocate), operator delete 0x00BFE9BC.
// Layout: engine/CEnvironmentThemeResourcePallette.h, engine/CBlendedEnvironmentTheme.h; STLport 4.6 vector = 12 bytes.
extern "C" void __cdecl free(void* block);              // 0x00BFEA14
void operator delete(void* block);                      // 0x00BFE9BC

// The out-of-line __destroy_aux 0x006B67A0 is the shared STLport template (fable_containers.h, FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL):
// its body stays visible, so VC7.1 homes the empty tag temporary on the live flags slot as retail does.
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#define FABLE_RETAIL_PALETTE_BUILD_PASS30
#define FABLE_RETAIL_PALETTE_DAY_ASSIGNMENT
#define FABLE_RETAIL_PALETTE_MUTABLE_VECTOR_COPY_PASS30
#define FABLE_RETAIL_PALETTE_VECTOR_BASE_SIZE_PASS30
#define FABLE_RETAIL_QUICK_MENU_PAIR_ALLOCATE_PASS27
#define FABLE_RETAIL_STLP_FILL_NOINLINE
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_COPY_BACKWARD_NOINLINE
#define FABLE_RETAIL_STLP_UNINITIALIZED_FILL_N_NOINLINE
#define FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
#define FABLE_RETAIL_PALETTE_THEME_DTOR_IMPLICIT_PASS30
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_NOINSTANTIATED
#define FABLE_RETAIL_CDEFINITIONMANAGER_PASS22_GETDEF_INDEX_BODY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CENVIRONMENTTHEMEDAYSETDEF
#define FABLE_RETAIL_CBLENDEDENVIRONMENTTHEME_ASSIGN
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR
#include "fable_string.h"
#include "engine/CEnvironmentThemeDaySetDef.h"
#include "engine/CEnvironmentThemeResourcePallette.h"
#include "engine/CGameDefinitionManager.h"

// __destroy_aux<CEnvironmentThemeSetDay*> (retail 0x006B6FF0, CArray<CEnvironmentThemeSetDay> DaySets): the explicit
// destructor call that emits the COMDAT.
void DestroyThemeSetDay_006b6f10(NEnvironmentInternal::CEnvironmentThemeSetDay* p) { p->~CEnvironmentThemeSetDay(); }