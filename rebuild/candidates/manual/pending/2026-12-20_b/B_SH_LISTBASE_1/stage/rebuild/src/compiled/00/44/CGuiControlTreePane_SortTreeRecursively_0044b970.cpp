// std::_List_base<EPlayerMode, std::allocator<EPlayerMode> >::~_List_base() -- STLport 4.6 list base destructor: free every node, then the sentinel
// Leaf: ??1?$_List_base@W4EPlayerMode@@V?$allocator@W4EPlayerMode@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0044B970, 62 bytes, thiscall. The 5-byte jump to it at 0x0044BA10 is ~list.
// Element type: CPlayer::PlayerModes (Ego_r.pdb: list<EPlayerMode>); called by ~CPlayer 0x00488020.
// Model: explicit instantiation of the shared header (as the landed 0x006F09D0).
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
enum EPlayerMode;
template std::_List_base<EPlayerMode, std::allocator<EPlayerMode> >::~_List_base();
