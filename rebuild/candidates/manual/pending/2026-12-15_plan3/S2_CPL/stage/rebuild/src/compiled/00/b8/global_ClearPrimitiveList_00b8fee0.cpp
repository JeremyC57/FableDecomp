// Leaf: ?ClearPrimitiveList@CEngineInternalPrimitiveBase@@SIXPAV1@@Z
// Name fix (PLAN3 S2_CPL, Ego_r.pdb + FableWin.pdb ?ClearPrimitiveList@CEngineInternalPrimitiveBase@@SIXPAV1@@Z, as 0x00B94B50 binds it):
//   0x00B8FEE0 is the static __fastcall member CEngineInternalPrimitiveBase::ClearPrimitiveList, declared in the local model (was the free function CEngineInternalPrimitiveBase_ClearPrimitiveList) (same code: ecx = the first primitive).
class CEngineInternalPrimitiveBase
{ public:
    char pad0[0x20];
    void* GridCell;      // +0x20
    char pad1[0x14];
    CEngineInternalPrimitiveBase* NextPrimitive; // +0x38
    void* RefPrimitive;      // +0x3c
    void* NextLayerMask;      // +0x40
    void* RefLayerMask;      // +0x44
    static void __fastcall ClearPrimitiveList(CEngineInternalPrimitiveBase* self);   // Ego_r.pdb / FableWin.pdb static __fastcall
};

void __fastcall CEngineInternalPrimitiveBase::ClearPrimitiveList(CEngineInternalPrimitiveBase* self)
{
    CEngineInternalPrimitiveBase* p = self;
    while (p != 0)
    {
        CEngineInternalPrimitiveBase* next = p->NextPrimitive;
        p->GridCell = 0;
        p->NextPrimitive = 0;
        p->RefPrimitive = 0;
        p->NextLayerMask = 0;
        p->RefLayerMask = 0;
        p = next;
    }
}