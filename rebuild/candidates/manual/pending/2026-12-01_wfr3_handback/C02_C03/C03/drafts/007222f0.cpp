// CCountedPointer<CTCAppearanceMorphBase::CMeshMorphSet>::Reset(T* data) -- drop the shared count block (destroying the morph set on the last reference), then adopt data with a fresh block
// Leaf: ?Reset@?$CCountedPointer@VCMeshMorphSet@CTCAppearanceMorphBase@@@@QAEXPAVCMeshMorphSet@CTCAppearanceMorphBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007222F0, oracle length 103 bytes, thiscall `ret 4`. Stores DeleteData 0x007222B0.
// Retail bytes:  push esi ; mov esi,ecx ; mov eax,[esi+4] ; test eax,eax ; je A ; dec dword ptr [eax] ; mov eax,[esi+4] ; cmp dword ptr [eax],0 ; jne A ; mov ecx,[eax+8] ; call [eax+4] ; mov eax,[esi+4] ; push eax ; call operator delete ; add esp,4 ; A: mov eax,[esp+8] ; test eax,eax ; mov dword ptr [esi+4],0 ; mov [esi],eax ; je Z ; push 0Ch ; call operator new ; add esp,4 ; test eax,eax ; je N ; mov ecx,[esi] ; mov dword ptr [eax],1 ; mov dword ptr [eax+4],offset Destroy ; mov [eax+8],ecx ; mov [esi+4],eax ; pop esi ; ret 4 ; N: xor eax,eax ; mov [esi+4],eax ; Z: pop esi ; ret 4
// Names (wfr3 C03 u2): T = CTCAppearanceMorphBase::CMeshMorphSet, the T of the stored deleter 0x007222B0 (its own row's self
//   ?DeleteData@?$CCountedPointer@VCMeshMorphSet@CTCAppearanceMorphBase@@@@SIXPAX@Z, NF62); the tracker's PDB spelling for this address is
//   ?Reset@?$CCountedPointer@VCMeshMorphSet@CTCAppearanceMorphBase@@@@QAEXPAVCMeshMorphSet@CTCAppearanceMorphBase@@@Z. Was the stand-in
//   CCountedPointer_007222b0::Reset(void*) with a row-local count block and the free deleter Destroy_007222b0.
// Form (NF371 / the landed 0x00BB64A0 recipe): a strong explicit specialization of engine/CCountedPointer.h's member with the landed body
//   (ReleaseData written out; Data = data; for a non-null data the count block re-reads Data through `this`; a failed new leaves Info 0).
//   FABLE_RETAIL_CCOUNTEDPOINTER_RESET_CAMERA_DECL keeps the in-class body out, so no ReleaseData<CMeshMorphSet> COMDAT is instantiated
//   (the explicit instantiation of the default body emits one, NEQ against retail's out-of-line copy 0x0071E8A0: NF559-1);
//   FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY leaves the stored deleter an external reference to its owner row 0x007222B0.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE
#define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE_MESHMORPHSET
#define FABLE_RETAIL_CENGINETEXTUREMORPHSET
#define FABLE_RETAIL_CCOUNTEDPOINTER_RESET_CAMERA_DECL
#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CCountedPointer.h"
#include "engine/CTCAppearanceMorphBase.h"
template <>
void CCountedPointer<CTCAppearanceMorphBase::CMeshMorphSet>::Reset(CTCAppearanceMorphBase::CMeshMorphSet* data)
{
    if (Info) {
        --Info->RefCount;
        if (Info->RefCount == 0) {
            Info->DeleteFunc(Info->Data);
            delete Info;
        }
    }
    Info = 0;
    Data = data;
    if (data)
        Info = new CCPPointerInfo(1, DeleteData, (void*)Data);   // re-read through `this` (retail loads [esi] for the block), not the argument
}
