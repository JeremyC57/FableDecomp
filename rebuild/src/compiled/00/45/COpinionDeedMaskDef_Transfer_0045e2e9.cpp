#pragma optimize("s",on)
// Byte-exact reconstruction of COpinionDeedMaskDef::Transfer @ 0x0045e2e9
// Leaf: ?Transfer@COpinionDeedMaskDef@@UAEXAAVCPersistContext@@@Z
// Name fix (NF520, 2026-11-30; HP25 SLOT_NAME_FIXES same_scope, RHP25-5): was the stand-in self ?Transfer@COpinionDeedMaskDef@@QAEXPAVCPersistContext@@@Z
//   (non-virtual, pointer parameter). Ego_r.pdb + FableWin.pdb ?Transfer@COpinionDeedMaskDef@@UAEXAAVCPersistContext@@@Z; retail vftable 0x01233DEC
//   (COpinionDeedMaskDef) slot 18 = this address (rtti-vtables-full.tsv, the only vftable holding it); the landed vftable emitter 0x00456D25
//   binds that spelling at its slot 18. The empty local model takes the vfptr (R488-1: no field to move); pointer -> reference of the same
//   type (R489-3: the body only forwards ctx). The callees keep their HEAD spellings (debt).

struct SubA;   // object at self+0x39
struct SubB;   // object at self+0x3c

// CPersistContext exposes two transfer helpers; each is a default __fastcall
// member (ctx in ecx, object pushed on the stack).
class CPersistContext { public:
    template <class T> void Transfer(T& value);   // 0x43314a
    void XferB(SubB* o);   // 0x45e30a
};

class COpinionDeedMaskDef { public:
    virtual void Transfer(CPersistContext& ctx);
};

void COpinionDeedMaskDef::Transfer(CPersistContext& ctx)
{
    char* base = reinterpret_cast<char*>(this);
    ctx.Transfer(*(bool*)(reinterpret_cast<SubA*>(base + 0x39)));
    ctx.XferB(reinterpret_cast<SubB*>(base + 0x3c));
}