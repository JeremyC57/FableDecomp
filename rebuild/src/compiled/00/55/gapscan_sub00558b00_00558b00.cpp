// std::list<EGameAction>::~list() -- STLport 4.6 list destructor: a tail jump to ~_List_base 0x00558AA0
// Leaf: ??1?$list@W4EGameAction@@V?$allocator@W4EGameAction@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00558B00, 5 bytes.
// Name: FableWin.pdb 0x022B3DB0, ui_key_redefiner.obj (one PDB name set). No reference in retail; CKeyRedefiner has the member std::list<EGameAction>
//   Actions, and the landed constructor 0x00558660 holds the same pick-any copy.
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_BASE_OUTOFLINE
#include "stlport/fable_containers.h"
enum EGameAction;
template std::list<EGameAction, std::allocator<EGameAction> >::~list();
