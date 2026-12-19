// Leaf: ??0?$CCountedPointer@VCEngineSimulationBase@@@@QAE@PAVCEngineSimulationBase@@@Z
// CCountedPointer<CEngineSimulationBase>::CCountedPointer(T*) -- store the object; when non-null allocate the 12-byte count block (count 1, destroy routine @ 0x00BA7990, the object re-read from the member), else null the block
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BA7CF0, oracle length 78 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  mov eax,[object] ; test eax,eax ; push esi ; mov esi,ecx ; mov [esi],eax ; je Z ; push 0Ch ; call operator new ; add esp,4 ; test eax,eax ; je F ; mov ecx,[esi] ; mov dword ptr [eax],1 ; mov dword ptr [eax+4],offset destroy ; mov [eax+8],ecx ; mov [esi+4],eax ; mov eax,esi ; pop esi ; ret 4 ; F: xor eax,eax ; mov [esi+4],eax ; mov eax,esi ; pop esi ; ret 4 ; Z: mov dword ptr [esi+4],0 ; mov eax,esi ; pop esi ; ret 4
// Counted-pointer constructor from a raw pointer: the object is stored first, then the count
// block is `new`'d inline for a non-null object (VC's null check on the non-throwing
// allocation leaves the field null on failure) with count 1, the type-erased destroy routine
// @ 0x00BA7990 and the object re-read from the member (the allocation call could have
// changed it). The manifest label names one instantiation; the object type is opaque. One of
// 8 bodies of this shape.
// Naming (MC3_DELDATA_2): the count block's deleter 0x00BA7990 binds its PDB spelling ?DeleteData@?$CCountedPointer@VCEngineSimulationBase@@@@SIXPAX@Z (now a landed row),
//   declared by the shared engine/CCountedPointer.h under FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY (only its address is stored here, T is only
//   declared); was the free stand-in ?CountedDestroy_00ba7990@@YIXPAX@Z. Same pattern as the landed 0x0065E198. Object otherwise unchanged.
// Respell (LF2_CPTRCTOR_1): was the stand-in self ??0CCountedPointer_00ba7cf0@@QAE@PAUCObject@@@Z (a local {object, block} model over an opaque CObject).
//   Now the in-class (T*) constructor of the shared engine/CCountedPointer.h, explicitly instantiated for T = CEngineSimulationBase (pick-any COMDAT, `ret 4`).
// T = CEngineSimulationBase, proven by: (1) the count block stores 0x00BA7990, the landed row ?DeleteData@?$CCountedPointer@VCEngineSimulationBase@@@@SIXPAX@Z,
//   which only CCountedPointer<CEngineSimulationBase>::CCountedPointer(T*) stores; (2) FableWin.pdb 0x02E86190 names ??0?$CCountedPointer@VCEngineSimulationBase@@@@QAE@PAVCEngineSimulationBase@@@Z.
#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY
#include "engine/CCountedPointer.h"
class CEngineSimulationBase;
template CCountedPointer<CEngineSimulationBase>::CCountedPointer(CEngineSimulationBase*);
