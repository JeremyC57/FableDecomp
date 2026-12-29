// Leaf: ?Transfer@CCreatureAbilityDef@@UAEXAAVCPersistContext@@@Z
// PLAN5 agent A (2026-12-17, P4A_TR1; coordinator ruling on the Transfer<>() unit): the CPersistContext calls bind the one-argument template
//   spelling ??$Transfer@T@CPersistContext@@QAEXAAT@Z of their targets (was: ?Xfer_00459363@CPersistContext@@QAEXPAX@Z).
// Size mode: 0x00459353 is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
enum ECreatureAbility { };   // PLAN5 P4A_TR1: the Transfer<T> argument type
class CPersistContext {
public:
    template <class T> void Transfer(T& value);   // the one-argument CPersistContext::Transfer<T> (PLAN5 P4A_TR1)
 public:  };
struct CCreatureAbilityDef { char pad[0x3c - 4]; virtual void Transfer(CPersistContext& ctx); };   // the vptr takes +0x00
void CCreatureAbilityDef::Transfer(CPersistContext& ctx){ ctx.Transfer(*(ECreatureAbility*)(reinterpret_cast<char*>(this) + 0x3c)); }
// Stand-in (owner rule 2026-11-05): the real method on a stand-in class named after the real class (retail ?Transfer@CCreatureAbilityDef@@UAEXAAVCPersistContext@@@Z); evidence: RTTI vtable slot + PDB name set.
