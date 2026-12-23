// CGuiVarTransferStruct::Add(CGuiVarTransferBase* var) -- takes ownership of a transfer variable: wraps it in a counted pointer and appends that to the member list (+8)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AEEF40, length 146 bytes (padded to 160).
// Callees: operator new @ 0x00BFEA1A (the 12-byte count block, null-checked), the per-type deleter @ 0x00AF0710 stored in
//          the block, the counted-pointer vector's reallocating insert @ 0x00AF0FA0 (position, value by reference, the
//          empty tag, count 1, true), operator delete @ 0x00BFE9BC.
// Shape: `Members.push_back(CCountedPointer<T>(var))` -- the temporary sits in the 8-byte frame (object word stored before
// the block is made, `Info = var ? new SCountBlock(var) : 0`); the retail push_back is inlined (in-place null-checked copy
// construction with the reference bump, `add [ecx+4],8`, else the insert with the tag in the dead argument slot); the
// temporary's destructor releases the block from the registers.
// Model: local (the member vector at +8; the variable type is opaque).
// Leaf: ?Add@CGuiVarTransferStruct@@QAEXPAVCGuiVarTransferBase@@@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the local SCountBlock (= CCPPointerInfo) members m_references->RefCount, m_pfnDestroy->DeleteFunc, m_pObject->Data are the header CCPPointerInfo's (same offsets). Spellings unified: 00af0710: ?DestroyGuiVarTransfer@@YIXPAX@Z -> ?DeleteData@?$CCountedPointer@VCGuiVarTransferBase@@@@SIXPAX@Z
#include <new>
void* __cdecl operator new(unsigned int size);     // 0x00BFEA1A
void __cdecl operator delete(void* p);             // 0x00BFE9BC
class CGuiVarTransferBase { public:
    virtual ~CGuiVarTransferBase();   // slot 0: DeleteData 0x00AF0710 calls [vtable+0] with 1
};
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE   // the growth path stays a call, its body visible in this TU as in retail
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
class CGuiVarTransferStruct { public:
    virtual void v00();
    long                                                m_04;
    std::vector<CCountedPointer<CGuiVarTransferBase> > Members;   // +0x08
    void Add(CGuiVarTransferBase* var);
};

void CGuiVarTransferStruct::Add(CGuiVarTransferBase* var)
{
    Members.push_back(CCountedPointer<CGuiVarTransferBase>(var));
}