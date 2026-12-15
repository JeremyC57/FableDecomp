// CEngine::ClipBox(const C3DBoundingBox&) -- build the box's world matrix and ask the engine camera whether the box is clipped
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B242A0, length 35 bytes.
// Callees: C3DBoundingBox::CalculateMatrix(CMatrix3x4*) @ 0x00ADEBC0 (on the argument), CEngineCamera::ClipBox(CMatrix3x4*) @ 0x00B30610 (on the engine camera
// singleton @ 0x01436EA0, bool result). Shape: the 48-byte matrix local is uninitialised (`sub esp,30h`), `this` is never read (`mov ecx,[esp+4]` at once);
// `ret 4`.
// Leaf: ?ClipBox@CEngine@@UBE_NABVC3DBoundingBox@@@Z
// Name fix (PLAN3 S2_E2U, RTTI vtable slot + Ego_r.pdb): the member is virtual in retail (its vftable slot, RTTI class CEngine); the local model
//   declares it public virtual const (the model has no data members, so nothing moves).
class CMatrix3x4 { public:
    float m_rows[12];
};

class C3DBoundingBox { public:
    void CalculateMatrix(CMatrix3x4& matrix) const;   // 0x00ADEBC0 (NF313: the PDB parameter type, both PDBs)
};

class CEngineCamera { public:
    bool ClipBox(const CMatrix3x4& matrix) const;  // 0x00B30610  NF37: Ego_r + FableWin ?ClipBox@CEngineCamera@@QBE_NABVCMatrix3x4@@@Z
};
// NF44 (round 6): the camera singleton 0x01436EA0 is Ego_r.pdb / FableWin.pdb ?GPCamera@NEngineInternal@@3PAVCEngineCamera@@A
// (was the address-named g_pEngineCamera_01436ea0). The row's one-method CEngineCamera view is pre-existing (not ported here).
namespace NEngineInternal { extern CEngineCamera* GPCamera; }   // 0x01436EA0

class CEngine { public:
    virtual bool ClipBox(const C3DBoundingBox& box) const;
};

bool CEngine::ClipBox(const C3DBoundingBox& box) const
{
    CMatrix3x4 matrix;
    box.CalculateMatrix(matrix);
    return NEngineInternal::GPCamera->ClipBox(matrix);
}