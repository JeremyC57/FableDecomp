// std::_Rb_tree<long, pair<long const, CEnginePrimitiveHandle> >::~_Rb_tree() -- STLport 4.6 (stlport/fable_map.h), explicit instantiation
// Leaf: ??1?$_Rb_tree@JU?$pair@$$CBJVCEnginePrimitiveHandle@@@std@@U?$_Select1st@U?$pair@$$CBJVCEnginePrimitiveHandle@@@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJVCEnginePrimitiveHandle@@@std@@@2@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004E6DF5, 23 bytes; RELOCATION_MATCH at HEAD of this kit.
// Identity (LF22, LF22_RBTREE_1; best evidence, one source): the retail caller(s) 0x005B7049 (CTCInventoryClothing::~CTCInventoryClothing) bind this
//   address under exactly this spelling (census); no PDB name set lists STL instances, so the instance types are the callers'
//   (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ?OnReadFinished_3@@YIXPAUCActiveFile@@@Z.
//   The body is the shared header's STLport member; the explicit instantiation emits it as its own COMDAT.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CTOR_OUTOFLINE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_VTABLE
#define FABLE_RETAIL_CTCINVENTORYBASE_LIFETIMES
#define FABLE_RETAIL_CTCINVENTORYBASE_PASS22_DTOR
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CBASE_ORIGINAL_MEMBERS_PASS22
#define FABLE_RETAIL_CLOTHING_MANNEQUIN_DRAW
#define FABLE_RETAIL_CLOTHING_LIFETIME_PASS33
#define FABLE_RETAIL_CTCINVENTORYCLOTHING_CALCULATE
#define FABLE_RETAIL_CTCINVENTORYCLOTHING_SCREEN
#define FABLE_RETAIL_CTCINVENTORYCLOTHING_MENUENTRIES
#define FABLE_RETAIL_CTCINVENTORYCLOTHING_LISTS
#define FABLE_RETAIL_CTCINVENTORYCLOTHING_ACTIVATE
#define FABLE_RETAIL_CTCINVENTORYCLOTHING_SELECT
#define FABLE_RETAIL_CTCINVENTORYCLOTHING_VSLOTS
#define FABLE_RETAIL_CTCINVENTORYCLOTHING_HISCREEN
#define FABLE_RETAIL_CTCINVENTORYCLOTHING_GLOBALUPDATE
#define FABLE_RETAIL_CTCINVENTORYCLOTHING_PROCESSBUTTONARELEASED
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_FLASH_MAP_CTOR_DECL_PASS30
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_PROJECTILE_COUNTED_DTOR_PASS30
#define FABLE_RETAIL_PROJECTILE_COUNTED_RELEASE_PASS30
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_ORIGINAL_SCOPES_PASS22
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RESET_ADOPT
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RESET_FORCEINLINE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RELEASE_FORCEINLINE
#define FABLE_RETAIL_MORPHING_SPRITE_DRAW_PASS29
#define FABLE_RETAIL_PROJECTILE_HANDLE_SPEED_PASS30
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_CLEAR_FORCEINLINE
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/CTCInventoryClothing.h"
#include "stlport/fable_map.h"
#pragma optimize("s", on)

template std::_Rb_tree<long, std::pair<long const, CEnginePrimitiveHandle>, std::_Select1st<std::pair<long const, CEnginePrimitiveHandle> >, std::less<long>, std::allocator<std::pair<long const, CEnginePrimitiveHandle> > >::~_Rb_tree<long, std::pair<long const, CEnginePrimitiveHandle>, std::_Select1st<std::pair<long const, CEnginePrimitiveHandle> >, std::less<long>, std::allocator<std::pair<long const, CEnginePrimitiveHandle> > >(void);
