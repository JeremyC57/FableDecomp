// std::vector<CDefPointer<const CThingBaseDef> >::_M_insert_overflow -- STLport 4.6: grow to size + max(size, n), copy both halves and construct the new elements between them
// Leaf: ?_M_insert_overflow@?$vector@V?$CDefPointer@$$CBVCThingBaseDef@@@@V?$allocator@V?$CDefPointer@$$CBVCThingBaseDef@@@@@std@@@std@@IAEXPAV?$CDefPointer@$$CBVCThingBaseDef@@@@ABV3@ABU__false_type@2@I_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005B3275, 176 bytes, `ret 14h`.
// Element: CDefPointer<const CThingBaseDef> (4 bytes, Ego_r.pdb `CDefPointeeBase* Object`; the copy ctor adds a reference
// at pointee + 4 inline, the destructor is out of line).
// Identity (correction of the earlier CDefPointer<const CTattooDef> attribution; no identical-code folding in retail, so
// all seven call sites use one instantiation): CTCHeroMorph::AddTattoo 0x0071D7C0 / 0x0071D940 / 0x0071DA70 and
// OnSerialise 0x0071D020 push onto CTCHeroMorph::Tattoos, CTCObjectAugmentations::AddNewSlot 0x00766D70 onto
// CTCObjectAugmentations::Augmentations -- both vector<CDefPointer<const CThingBaseDef> > in struct_layouts_egor -- and
// the landed back_insert_iterator<vector<CDefPointer<const CThingBaseDef> > >::operator= 0x00721D30 (GetTattooThings'
// copy) calls it as well; the CTattooDef vector's own growth path is 0x00721B10 (CTCHeroMorph::GetTattoos 0x0071DD50,
// PDB vector<CDefPointer<const CTattooDef> >&). Callers: its push_back @ 0x005B3325 (CTCInventoryTrade::ApplyTattooCard
// 0x005AD39D and AddTattoo(long)), plus the inline push_backs at 0x0071D34F .. 0x0076BA5A.
// Callees: malloc @ 0x00BFEA0E (the inline allocate), __uninitialized_copy(first, last, result, const __false_type&)
// @ 0x005B1479 and __uninitialized_fill_n(first, n, x, const __false_type&) @ 0x005B149F (both `/Gr` `__fastcall`),
// vector::_M_clear() @ 0x005B31EC (`_Destroy` through 0x005B26E9, then free 0x00BFEA14).
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_QUICK_MENU_PAIR_CONSTRUCT_PASS27
#define FABLE_RETAIL_STLP_VECTOR_CLEAR_DECL
#pragma optimize("s", on)
#include "fable_compiler.h"
#include "stlport/fable_containers.h"
#include "engine/CDefPointer.h"
class CThingBaseDef;
template void std::vector<CDefPointer<const CThingBaseDef> >::_M_insert_overflow(CDefPointer<const CThingBaseDef>*, const CDefPointer<const CThingBaseDef>&, const std::__false_type&, unsigned int, bool);
