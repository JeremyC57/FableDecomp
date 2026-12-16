// CEnginePrimitiveRenderer2D::AddPrimitive @ 0x00b4a670
// Leaf: ?AddPrimitive@CEnginePrimitiveRenderer2D@@QAEXAAVCEngineInternalPrimitiveBase@@@Z
// PDB: Ego_r.pdb + FableWin.pdb ?AddPrimitive@CEnginePrimitiveRenderer2D@@QAEXAAVCEngineInternalPrimitiveBase@@@Z (P4A_C7H: both PDBs' object
//   order place it between SetLightingParameters 0x00B4A5F0 and Layer2DToSortDistance 0x00B4A6A0; was the free __fastcall stand-in
//   CEnginePrimitiveRenderer2D_AddPrimitive(CEnginePrimitiveRenderer2D*, int, CEngineInternalPrimitiveBase*)).
// void CEnginePrimitiveRenderer2D::AddPrimitive(CEngineInternalPrimitiveBase& prim): link the primitive into First2DDisplacementPrim (+0x44)
//   when its flag 0x400 is set, else into First2DPrim (+0x40).

class CEngineInternalPrimitiveBase;
class CEnginePrimitiveRenderer2D { public:
    void AddPrimitive(CEngineInternalPrimitiveBase& prim);   // 0x00B4A670
    char pad[0x100];
};

// helper at 0xb8fdf0 is a thiscall member on the primitive taking one pointer arg.
class CEngineInternalPrimitiveBase {
public:
    void AddToList(CEngineInternalPrimitiveBase**a0);   // 0x00B8FDF0 (Ego_r.pdb ?AddToList@CEngineInternalPrimitiveBase@@QAEXPAPAV1@@Z)
private: public:
    char pad0[0x0c];
    unsigned int flags;   // +0x0c
};

void CEnginePrimitiveRenderer2D::AddPrimitive(CEngineInternalPrimitiveBase& prim)
{
    if (prim.flags & 0x400)
        prim.AddToList((CEngineInternalPrimitiveBase**)((char*)this + 0x44));
    else
        prim.AddToList((CEngineInternalPrimitiveBase**)((char*)this + 0x40));
}
