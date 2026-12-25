// std::__final_insertion_sort of std::pair<long, CCountedPointer<CContainmentVolume> >
// Leaf: ??$__final_insertion_sort@PAU?$pair@JV?$CCountedPointer@VCContainmentVolume@@@@@std@@V?$CKeyPairCompareLess@JV?$CCountedPointer@VCContainmentVolume@@@@@@@std@@YIXPAU?$pair@JV?$CCountedPointer@VCContainmentVolume@@@@@0@0V?$CKeyPairCompareLess@JV?$CCountedPointer@VCContainmentVolume@@@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00827350, oracle length 80 bytes.
// Retail bytes:  push esi ; mov esi,edx ; sub edx,ecx ; (divide by 12) ; cmp eax,10h ; jle S ; push ebx ; mov ebx,[comp] ; push edi ; lea edi,[ecx+0xc0] ; push ebx ; mov edx,edi ; call __insertion_sort ; push ebx ; push 0 ; mov edx,esi ; mov ecx,edi ; call __unguarded_insertion_sort_aux ; pop edi ; pop ebx ; pop esi ; ret 4 ; S: mov edx,[comp] ; push edx ; mov edx,esi ; call __insertion_sort ; pop esi ; ret 4
// Body: the shared template (stlport/fable_containers.h); element type of the callers in the same instantiation
#define FABLE_RETAIL_STLP_FINAL_INSERTION_SORT_BODY
#include "stlport/fable_containers.h"
#include "engine/CVectorMap.h"
#include "engine/CCountedPointer.h"
class CContainmentVolume;
typedef std::pair<long, CCountedPointer<CContainmentVolume> > SElement;
typedef CKeyPairCompareLess<long, CCountedPointer<CContainmentVolume> > SCompare;
template void __fastcall std::__final_insertion_sort(SElement*, SElement*, SCompare);
