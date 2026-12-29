// Leaf: ?Transfer@CSimVoicesDef@@UAEXAAVCPersistContext@@@Z
// PLAN5 agent A (2026-12-17, P4A_TR1; coordinator ruling on the Transfer<>() unit): the CPersistContext calls bind the one-argument template
//   spelling ??$Transfer@T@CPersistContext@@QAEXAAT@Z of their targets (was: ?Xfer_00464b9a@CPersistContext@@QAEXPAX@Z).
// Name fix (NF520, 2026-11-30; HP25 SLOT_NAME_FIXES same_scope, RHP25-5): was the stand-in self ?Transfer@CSimVoicesDef@@QAEXPAVCPersistContext@@@Z
//   (non-virtual, pointer parameter). Ego_r.pdb + FableWin.pdb ?Transfer@CSimVoicesDef@@UAEXAAVCPersistContext@@@Z; retail vftable 0x012337BC
//   (CSimVoicesDef) slot 18 = this address (rtti-vtables-full.tsv, the only vftable holding it); the landed CSimVoicesDef vftable emitter
//   0x00455e72 binds that spelling at its slot 18. Local model: `virtual` with the leading pad shrunk by the vfptr so +0x3c is kept
//   (R1 / R488-1); pointer -> reference of the same type (R489-3: the body only forwards ctx). The callee keeps its HEAD spelling (debt).
// Size mode: 0x00464B8A is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
class CSimVoice;   // PLAN5 P4A_TR1: the Transfer<T> argument type
class CPersistContext {
public:
    template <class T> void Transfer(T& value);   // the one-argument CPersistContext::Transfer<T> (PLAN5 P4A_TR1)
 public:  };
struct CSimVoicesDef { virtual void Transfer(CPersistContext& ctx); char pad[0x38]; };
void CSimVoicesDef::Transfer(CPersistContext& ctx){ ctx.Transfer(*(CSimVoice*)(reinterpret_cast<char*>(this) + 0x3c)); }
