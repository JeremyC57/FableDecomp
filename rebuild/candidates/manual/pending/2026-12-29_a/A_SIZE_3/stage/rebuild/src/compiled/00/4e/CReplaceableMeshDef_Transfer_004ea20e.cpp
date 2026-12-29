// Leaf: ?Transfer@CReplaceableMeshDef@@UAEXAAVCPersistContext@@@Z
// PLAN5 agent A (2026-12-17, P4A_TR1; coordinator ruling on the Transfer<>() unit): the CPersistContext calls bind the one-argument template
//   spelling ??$Transfer@T@CPersistContext@@QAEXAAT@Z of their targets (was: ?Xfer_004ea21e@CPersistContext@@QAEXPAX@Z).
// Size mode: 0x004EA20E is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
namespace NGraphicAppearance { class CReplaceableMeshes; }   // PLAN5 P4A_TR1: the Transfer<T> argument type
class CPersistContext {
public:
    template <class T> void Transfer(T& value);   // the one-argument CPersistContext::Transfer<T> (PLAN5 P4A_TR1)
 public:  };
struct CReplaceableMeshDef { char pad[0x28 - 4]; virtual void Transfer(CPersistContext& ctx); };   // the vptr takes +0x00
void CReplaceableMeshDef::Transfer(CPersistContext& ctx){ ctx.Transfer(*(NGraphicAppearance::CReplaceableMeshes*)(reinterpret_cast<char*>(this) + 0x28)); }
// Stand-in (owner rule 2026-11-05): the real method on a stand-in class named after the real class (retail ?Transfer@CReplaceableMeshDef@@UAEXAAVCPersistContext@@@Z); evidence: RTTI vtable slot + PDB name set.
