// std::vector<CQuickAccessItemButtonGuiDef>::erase(first, last) -- moves the tail down and destroys what is left over
// Leaf: ?erase@?$vector@VCQuickAccessItemButtonGuiDef@@V?$allocator@VCQuickAccessItemButtonGuiDef@@@std@@@std@@QAEPAVCQuickAccessItemButtonGuiDef@@PAV3@0@Z
// Name: no PDB lists this instance; the STLport 4.6 name on the proven types. Retail: Fable.exe (TLC, VC7.1) @ 0x0047616E, 60 bytes.
// Flags: /Gr
// Callees: std::__copy_ptrs 0x004761AA, std::__destroy_aux 0x00450A3C. The only caller is resize 0x00476123.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_FALSE_TAG_POD
#define FABLE_RETAIL_STLP_COPY_PTRS_FALSE_FASTCALL_DECL
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CQuickAccessItemButtonGuiDef.h"
#pragma optimize("y", off)
#pragma optimize("s", on)

template CQuickAccessItemButtonGuiDef* std::vector<CQuickAccessItemButtonGuiDef>::erase(CQuickAccessItemButtonGuiDef*, CQuickAccessItemButtonGuiDef*);
