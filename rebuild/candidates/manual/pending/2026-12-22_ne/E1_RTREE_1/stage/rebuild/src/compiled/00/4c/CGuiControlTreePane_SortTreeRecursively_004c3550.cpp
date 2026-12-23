// std::_List_base::~_List_base() -- STLport 4.6: free every node, reset the header to the empty list, free the header
// Leaf: ??1?$_List_base@PAVCAGraphicAppearanceComponent@NGraphicAppearance@@V?$allocator@PAVCAGraphicAppearanceComponent@NGraphicAppearance@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004C3550, 62 bytes.
// Type: ~CTCGraphicAppearance 0x004C5DA0 destroys its member Components (+0x3c) with it; Ego_r.pdb types that member
//   std::list<CAGraphicAppearanceComponent*>.
// Name: ~list is a separate function, 0x004C3E60: one jump to this address, as STLport's `~list() { }` over a base destructor that stays a call. So this
//   one is the base's. STLport instances of _List_base are in no PDB name set: descriptive_names.tsv.
// Was the generated name ?dtor_004c3550@@YIXPAUTreeList@@@Z.
#define FABLE_RETAIL_STLP_LIST
#include "fable_compiler.h"
#include "stlport/fable_containers.h"
namespace NGraphicAppearance { class CAGraphicAppearanceComponent; }

template std::_List_base<NGraphicAppearance::CAGraphicAppearanceComponent*, std::allocator<NGraphicAppearance::CAGraphicAppearanceComponent*> >::~_List_base();
