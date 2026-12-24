// CTCElectrocutedEffect::~CTCElectrocutedEffect() -- electrocuted-effect component dtor: fade or kill the effect thing, then the members in reverse order (the tint pointer vector, the effect pointer, the def pointer) and ~CTCBase
// Leaf: ??1CTCElectrocutedEffect@@UAE@XZ
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail: Fable.exe (TLC, VC7.1) @ 0x007CE730, 105 bytes, tail jump to the base destructor.
// Identity (proven): first store = vtable 0x0126F044, RTTI `.?AVCTCElectrocutedEffect@@` (CTCElectrocutedEffect : CTCBase); the
//   sole caller 0x007CED43 is the scalar deleting dtor 0x007CED40, slot 0 of that vtable. Ego_r.pdb
//   ??1CTCElectrocutedEffect@@UAE@XZ; the walked members (+0x20 intelligent pointer, +0x28 vector, +0x0C def) are its PDB layout.
//   Catalog label "CTCActionUseBuyHouse::~CTCActionUseBuyHouse" is propagated and wrong.
// Callees: CTCSpecialAbilities::FadeOrKillEffect(CIntelligentPointer<CThing>&) 0x0072ABD0 (static __fastcall, Ego_r.pdb
//   ?FadeOrKillEffect@CTCSpecialAbilities@@SIXAAV?$CIntelligentPointer@VCThing@@@@@Z), each TintList element's virtual dtor
//   (slot 0, flag 0), free 0x00BFEA14, CBaseIntelligentPointer::~CBaseIntelligentPointer 0x00A01C10, the def's Delete (slot 1),
//   CTCBase::~CTCBase 0x00686830 (tail jump).
// Layout: Ego_r.pdb CTCElectrocutedEffect less the vector growth (retail 0x34): PDef +0x0C, CurTime +0x10, FadeInTime +0x14,
//   FadeOutTimeStart +0x18, FadeOutTime +0x1C, PEffect +0x20, TintList +0x28. Same family as the landed ~CTCBurntEffect 0x007CDC20.
// Shape: the body is the one unconditional FadeOrKillEffect(PEffect) call; &PEffect stays in ebp for its member dtor.
// Unit: the file of the constructor 0x007CEB00; both PDBs have the two functions in tc_electrocuted_effect.obj.
#include "../src/compiled/00/7c/CTCElectrocutedEffect_CTCElectrocutedEffect_007ceb00.cpp"
