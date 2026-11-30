// Leaf: ?Transfer@CIdleSchedulerDef@@UAEXAAVCPersistContext@@@Z
// Name fix (NF520, 2026-11-30; HP25 SLOT_NAME_FIXES same_scope, RHP25-5): was the stand-in self ?Transfer@CIdleSchedulerDef@@QAEXPAVCPersistContext@@@Z
//   (non-virtual, pointer parameter). Ego_r.pdb + FableWin.pdb ?Transfer@CIdleSchedulerDef@@UAEXAAVCPersistContext@@@Z; retail vftable 0x01243124
//   (CIdleSchedulerDef) slot 18 = this address (rtti-vtables-full.tsv, the only vftable holding it); the landed CIdleSchedulerDef vftable emitter
//   0x004e3f21 binds that spelling at its slot 18. Local model: `virtual` with the leading pad shrunk by the vfptr so +0x3c is kept
//   (R1 / R488-1); pointer -> reference of the same type (R489-3: the body only forwards ctx). The callee keeps its HEAD spelling (debt).
class CPersistContext { public: void Xfer_004e6258(void* sub); };
struct CIdleSchedulerDef { virtual void Transfer(CPersistContext& ctx); char pad[0x38]; };
void CIdleSchedulerDef::Transfer(CPersistContext& ctx){ ctx.Xfer_004e6258(reinterpret_cast<char*>(this) + 0x3c); }
