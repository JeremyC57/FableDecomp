// CEnginePrimitiveManagerDecal::RenderSubPrimitive(CEngineSubPrimitiveBase& sub, ERenderPassType) -- when the decal primitive (at sub+0xc) is a landscape decal (byte +0x48), render it through the landscape path
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BBBB00, length 23 bytes.
// Callees: RenderLandscapeDecal @ 0x00BBAC60 (on `this`, ecx passed straight through; the primitive). Shape: the byte is tested through dl, the pass argument is unused.
// Leaf: ?RenderSubPrimitive@CEnginePrimitiveManagerDecal@@UAEXAAVCEngineSubPrimitiveBase@@W4ERenderPassType@@@Z
// Name fix (PLAN3 S2_E2U, RTTI vtable slot + Ego_r.pdb): the member is virtual in retail (its vftable slot, RTTI class CEnginePrimitiveManagerDecal); the local model
//   declares it public virtual, taking ERenderPassType (MS forward enum); the model has no data members, so nothing moves.
class CEngineInternalPrimitiveDecal { public:
    unsigned char _pad[0x48];
    bool          m_landscape;                     // +0x48
};

class CEngineSubPrimitiveBase { public:
    unsigned char                  _pad[0xc];
    CEngineInternalPrimitiveDecal* m_pPrimitive;   // +0x0c
};

enum ERenderPassType;                              // MS forward enum (int-sized)
class CEnginePrimitiveManagerDecal { public:
    protected: void RenderLandscapeDecal(CEngineInternalPrimitiveDecal& decal); public:   // 0x00BBAC60
    virtual void RenderSubPrimitive(CEngineSubPrimitiveBase& sub, ERenderPassType pass);
};

void CEnginePrimitiveManagerDecal::RenderSubPrimitive(CEngineSubPrimitiveBase& sub, ERenderPassType)
{
    CEngineInternalPrimitiveDecal* decal = sub.m_pPrimitive;
    if (decal->m_landscape)
        RenderLandscapeDecal(*decal);
}