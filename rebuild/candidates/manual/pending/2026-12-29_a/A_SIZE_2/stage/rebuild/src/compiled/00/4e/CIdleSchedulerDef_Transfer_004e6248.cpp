// Leaf: ?Transfer@CIdleSchedulerDef@@UAEXAAVCPersistContext@@@Z
// Name fix (NF520, 2026-11-30; HP25 SLOT_NAME_FIXES same_scope, RHP25-5): was the stand-in self ?Transfer@CIdleSchedulerDef@@QAEXPAVCPersistContext@@@Z
//   (non-virtual, pointer parameter). Ego_r.pdb + FableWin.pdb ?Transfer@CIdleSchedulerDef@@UAEXAAVCPersistContext@@@Z; retail vftable 0x01243124
//   (CIdleSchedulerDef) slot 18 = this address (rtti-vtables-full.tsv, the only vftable holding it); the landed CIdleSchedulerDef vftable emitter
//   0x004e3f21 binds that spelling at its slot 18. Local model: `virtual` with the leading pad shrunk by the vfptr so +0x3c is kept
//   (R1 / R488-1); pointer -> reference of the same type (R489-3: the body only forwards ctx). The callee keeps its HEAD spelling (debt).
// Size mode: 0x004E6248 is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
namespace std { template <class T1, class T2> struct pair; }
namespace std { template <class T1> class allocator; }
namespace std { template <class T1> struct less; }
namespace std { template <class T1, class T2, class T3, class T4> class map; }
enum EIdleStateGroup { EIdleStateGroup_Force32 = 0x7fffffff };
class CPersistContext { public: template <class T1, class T2> void TransferMap(std::map< T2 , T1 ,std::less< T2 >,std::allocator<std::pair< T2 const, T1 > > >&); };
struct CIdleSchedulerDef { virtual void Transfer(CPersistContext& ctx); char pad[0x38]; };
void CIdleSchedulerDef::Transfer(CPersistContext& ctx){ ((CPersistContext*)&ctx)->TransferMap< long,EIdleStateGroup >(*(std::map<EIdleStateGroup,long,std::less<EIdleStateGroup>,std::allocator<std::pair<EIdleStateGroup const,long> > >*)(reinterpret_cast<char*>(this) + 0x3c)); }
