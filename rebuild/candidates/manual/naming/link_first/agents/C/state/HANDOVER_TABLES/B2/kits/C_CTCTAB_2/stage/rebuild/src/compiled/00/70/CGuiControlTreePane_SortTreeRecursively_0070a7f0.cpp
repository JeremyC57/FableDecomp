// std::_List_base<CTCTextureDecal::CEntry>::~_List_base() -- STLport 4.6: clear the list in place, then free the head node
// Leaf: ??1?$_List_base@VCEntry@CTCTextureDecal@@V?$allocator@VCEntry@CTCTextureDecal@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0070A7F0, thiscall.
// Identity: the deleting destructor of CTCTextureDecal 0x0070B320 calls it for the member Decals, list<CTCTextureDecal::CEntry> (Ego_r.pdb). The other caller,
//   0x0070A930 (no row yet), is `jmp 0x0070A7F0`: list's own destructor. The name is STLport's; the PDB builds use Dinkumware, which has no _List_base.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CTCTEXTUREDECAL
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CEngineTextureDecal.h"
#include "engine/CTCTextureDecal.h"
template std::_List_base<CTCTextureDecal::CEntry, std::allocator<CTCTextureDecal::CEntry> >::~_List_base();
