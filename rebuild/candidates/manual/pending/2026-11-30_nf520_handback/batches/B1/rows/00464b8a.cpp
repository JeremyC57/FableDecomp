// Leaf: ?Transfer@CSimVoicesDef@@UAEXAAVCPersistContext@@@Z
// Name fix (NF520, 2026-11-30; HP25 SLOT_NAME_FIXES same_scope, RHP25-5): was the stand-in self ?Transfer@CSimVoicesDef@@QAEXPAVCPersistContext@@@Z
//   (non-virtual, pointer parameter). Ego_r.pdb + FableWin.pdb ?Transfer@CSimVoicesDef@@UAEXAAVCPersistContext@@@Z; retail vftable 0x012337BC
//   (CSimVoicesDef) slot 18 = this address (rtti-vtables-full.tsv, the only vftable holding it); the landed CSimVoicesDef vftable emitter
//   0x00455e72 binds that spelling at its slot 18. Local model: `virtual` with the leading pad shrunk by the vfptr so +0x3c is kept
//   (R1 / R488-1); pointer -> reference of the same type (R489-3: the body only forwards ctx). The callee keeps its HEAD spelling (debt).
class CPersistContext { public: void Xfer_00464b9a(void* sub); };
struct CSimVoicesDef { virtual void Transfer(CPersistContext& ctx); char pad[0x38]; };
void CSimVoicesDef::Transfer(CPersistContext& ctx){ ctx.Xfer_00464b9a(reinterpret_cast<char*>(this) + 0x3c); }
