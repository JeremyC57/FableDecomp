// std::_List_base<CCountedPointer<const CFileInstaller::CFileInfo> >::clear() -- STLport 4.6 _list.c clear: walk from the head's next node back to the head, releasing each node's counted pointer, free the node, re-link the head to itself
// Leaf: ?clear@?$_List_base@V?$CCountedPointer@$$CBVCFileInfo@CFileInstaller@@@@V?$allocator@V?$CCountedPointer@$$CBVCFileInfo@CFileInstaller@@@@@std@@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009C6CC0, oracle length 89 bytes, thiscall, plain `ret`. The head is re-read from `this` each iteration.
// Retail bytes:  push ebx ; mov ebx,ecx ; mov eax,[ebx] ; push edi ; mov edi,[eax] ; cmp edi,eax ; je E ; push ebp ; push esi ; xor ebp,ebp ; L: mov esi,edi ; mov eax,[esi+0xc] ; cmp eax,ebp ; mov edi,[edi] ; je F ; dec dword ptr [eax] ; mov eax,[esi+0xc] ; cmp [eax],ebp ; jne F ; mov ecx,[eax+8] ; call [eax+4] ; mov eax,[esi+0xc] ; push eax ; call operator delete ; add esp,4 ; F: push esi ; mov [esi+0x8],ebp ; mov [esi+0xc],ebp ; call free ; mov eax,[ebx] ; add esp,4 ; cmp edi,eax ; jne L ; pop esi ; pop ebp ; E: mov eax,[ebx] ; mov [eax],eax ; mov ebx,[ebx] ; mov [ebx+4],ebx ; pop ebx ; ret
// Identity: the clear of CFileInstaller::FilesToCopy / FilesToFinish (Ego_r.pdb type list<CCountedPointer<const
//   CFileInfo> >), called out of line by ~CFileInstaller 0x009C5170 (calls at 0x009C52AF and 0x009C52C8). Descriptive-by-library
//   (no PDB holds STL instance names).
// C32X run v1 (in place): was the invented CRetailList_CountedPointer::clear over local CCountedPointer / SCountBlock models; now the
//   shared stlport/fable_containers.h _List_base::clear body (in-class; explicit instantiation of that member only) over the shared
//   engine/CCountedPointer.h and engine/CFileInstaller.h, the form of the landed 0x00A80A20 (NF189).
#include "engine/CFileInstaller.h"
#include "stlport/fable_containers.h"
namespace std {
template void _List_base<CCountedPointer<const CFileInstaller::CFileInfo>, allocator<CCountedPointer<const CFileInstaller::CFileInfo> > >::clear();
}
