// CEngineLocalDetailGeneratorDef::Copy @ 0x00477288
// Leaf: ?Copy@CEngineLocalDetailGeneratorDef@@UAEXPBVCDefClassBase@@@Z
// Name fix (NF520, 2026-11-30; HP25 SLOT_NAME_FIXES same_scope, RHP25-5): was the stand-in self ?Copy@CEngineLocalDetailGeneratorDef@@QAEXPBVCDefClassBase@@@Z
//   (non-virtual). Ego_r.pdb + FableWin.pdb ?Copy@CEngineLocalDetailGeneratorDef@@UAEXPBVCDefClassBase@@@Z; retail vftable 0x01233674 slot 19 =
//   this address (rtti-vtables-full.tsv, the only vftable holding it); the landed vftable emitter 0x00455C8A binds that spelling at its slot 19.
//   Local model: the vfptr goes in the base (CDefClassBase::Copy is the PDB slot-19 member; declared only), its storage shrunk by 4 so the
//   base subobject stays at +0 and `sub` at +0x3c (R1 / R484-1). The callees keep their HEAD spellings (debt).
class CDefClassBase { public:
    virtual void Copy(CDefClassBase const* src);   // slot 19 (declared only)
    char base_storage[0x38];               // base subobject occupies +0x00..+0x3c (vfptr at +0)
    void Copy_00431ed0(CDefClassBase const* src);   // 0x431ed0 (thiscall)
};

struct MemberSub {
    char pad[8];
    void Copy(MemberSub const* src);       // 0x4772a7 (thiscall, ret 4)
};

class CEngineLocalDetailGeneratorDef : public CDefClassBase { public:
    MemberSub sub;   // at +0x3c
    virtual void Copy(CDefClassBase const* src);
};

void CEngineLocalDetailGeneratorDef::Copy(CDefClassBase const* src)
{
    CDefClassBase::Copy_00431ed0(src);
    this->sub.Copy((MemberSub const*)((char const*)src + 0x3c));
}