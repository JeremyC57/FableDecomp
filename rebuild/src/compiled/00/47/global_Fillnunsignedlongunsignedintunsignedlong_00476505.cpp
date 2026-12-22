// std::uninitialized_fill_n<CQuickAccessItemButtonGuiDef*, unsigned int, CQuickAccessItemButtonGuiDef>(first, n, x) -- copy-construct n elements
// Leaf: ??$uninitialized_fill_n@PAVCQuickAccessItemButtonGuiDef@@IV1@@std@@YIPAVCQuickAccessItemButtonGuiDef@@PAV1@IABV1@@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x00476505; size-optimised TU, no frame pointer; element 0x50 bytes, one stack argument (ret 4).
// Name: STLport 4.6 _uninitialized.h; its only caller is vector<CQuickAccessItemButtonGuiDef>::_M_fill_insert 0x00476212, and it constructs with
//   CQuickAccessItemButtonGuiDef's copy constructor 0x0046EE2D (Ego_r.pdb, FableWin.pdb).
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_UNINIT_FILL_N_FORCEINLINE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CQUICKACCESSITEMBUTTONGUIDEF_COPY_CTOR_DECL
#include "stlport/fable_containers.h"
#include "engine/CQuickAccessItemButtonGuiDef.h"
template CQuickAccessItemButtonGuiDef* __fastcall std::uninitialized_fill_n(CQuickAccessItemButtonGuiDef*, unsigned int, const CQuickAccessItemButtonGuiDef&);
