// std::__uninitialized_fill_n for CTestQuest -- STLport 4.6: copy-construct n copies of x into raw storage at first and return the end
// Leaf: ??$__uninitialized_fill_n@PAVCTestQuest@@IV1@@std@@YIPAVCTestQuest@@PAV1@IABV1@ABU__false_type@0@@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004AA0D0, 108 bytes, `ret 8` (__fastcall: first in ecx -> esi, n in edx ->
//   ebx, then the value reference and the __false_type tag reference on the stack).
// Callees: 0x0099EC30 CCharString copy ctor (six times: the compiler-generated CTestQuest copy constructor is inlined,
//   members in declaration order, the long ColourIndex copied through ecx).
// Caller: vector<CTestQuest>::_M_insert_overflow 0x004ADB50 (this chunk; `__uninitialized_fill_n(new_finish, fill_len,
//   x, __false_type())`).
// Layout: Ego_r.pdb CTestQuest (28 bytes): QuestName +0, HSPName +4, ColourIndex +8, DisplayName +0xC, IniFile +0x10,
//   OutiFile +0x14, QuestCardDefName +0x18.
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.
#include "stlport/fable_containers.h"
#include "engine/CTestQuest.h"
template CTestQuest* std::__uninitialized_fill_n<CTestQuest*,unsigned int,CTestQuest>(CTestQuest*, unsigned int, const CTestQuest&, const std::__false_type&);
