// CShaderResource::Uninitialise() -- close the shader bank, then clear the dword at +0x14
// Leaf: ?Uninitialise@CShaderResource@@AAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A5D7A0. Callees: CShaderResource::CloseShaderBank @ 0x00A5D750.
// Naming kit P4A_C7A (PLAN4 C7, PDB-hint pilot; ruling R11): ?Uninitialise@CShaderResource@@AAEXXZ is in the Ego_r (0x00BCF1F0) and FableWin
//   (0x032E9B50) name sets. Placement: Ego_r object order, name-blind (the bracket ordinal between the nearest agree_pdb neighbours gives this proc;
//   CloseShaderBank 0x00A5D750 = Ego_r 0x00BCF1A0 precedes it), and the caller match of R8: CShaderRenderManager::Uninitialise 0x0098A7A0 calls
//   this address, and its FableWin proc calls ?Uninitialise@CShaderResource@@AAEXXZ at the same position (FableWin's bracket counts differ: silent).
//   Was the placeholder ?M@S@@QAEXXZ on a row-local struct S; the row-local CShaderResource model is kept (HEAD's model; engine/CShaderResource.h
//   is not used, ruling R11) and gains the member and the +0x14 field the body clears.
class CShaderRenderManager;
class CShaderResource {
public:
    void CloseShaderBank();                 // 0x00A5D750
private:
    friend class CShaderRenderManager;      // Ego_r.pdb: Uninitialise is private, called by CShaderRenderManager::Uninitialise
    void Uninitialise();
    unsigned char _pad[0x14];
    long          ShadersWord14;            // +0x14 (inside the Shaders CArray at +0x08, Ego_r.pdb layout)
};
void CShaderResource::Uninitialise()
{
    CloseShaderBank();
    ShadersWord14 = 0;
}
