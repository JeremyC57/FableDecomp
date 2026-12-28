// std::vector<char>::erase(first, last) -- the STLport body: the characters behind the range move down
// Leaf: ?erase@?$vector@DV?$allocator@D@std@@@std@@QAEPADPAD0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0040F390, 58 bytes.
// Name: 0x008F8440 calls it at 0x008F8491 for LSocket::SendOutputQueue, a vector<char> in Ego_r.pdb; FableWin.pdb has it in user_profile_manager.obj, among whose functions it stands here.
// Callee: memmove 0x00BFEAE6.
#define FABLE_RETAIL_STLP_VECTOR
#include "stlport/fable_containers.h"

template char* std::vector<char, std::allocator<char> >::erase(char* first, char* last);
