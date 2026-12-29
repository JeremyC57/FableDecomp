// Leaf: ?Transfer@CEngineLocalDetailGeneratorDef@@UAEXAAVCPersistContext@@@Z
// Name fix (NF520, 2026-11-30; HP25 SLOT_NAME_FIXES same_scope, RHP25-5): was the stand-in self ?Transfer@CEngineLocalDetailGeneratorDef@@QAEXPAVCPersistContext@@@Z
//   (non-virtual, pointer parameter). Ego_r.pdb + FableWin.pdb ?Transfer@CEngineLocalDetailGeneratorDef@@UAEXAAVCPersistContext@@@Z; retail vftable 0x01233674
//   (CEngineLocalDetailGeneratorDef) slot 18 = this address (rtti-vtables-full.tsv, the only vftable holding it); the landed CEngineLocalDetailGeneratorDef vftable emitter
//   0x00455c8a binds that spelling at its slot 18. Local model: `virtual` with the leading pad shrunk by the vfptr so +0x3c is kept
//   (R1 / R488-1); pointer -> reference of the same type (R489-3: the body only forwards ctx). The callee keeps its HEAD spelling (debt).
// Size mode: 0x0047989B is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
namespace std { template <class T1> class allocator; }
namespace std { template <class T1, class T2> class vector; }
class CEngineLocalDetailLayerDef;
class CPersistContext { public: template <class T1> void TransferVectorOfSubComponents(std::vector< T1 ,std::allocator< T1 > >&); };
struct CEngineLocalDetailGeneratorDef { virtual void Transfer(CPersistContext& ctx); char pad[0x38]; };
void CEngineLocalDetailGeneratorDef::Transfer(CPersistContext& ctx){ ((CPersistContext*)&ctx)->TransferVectorOfSubComponents< CEngineLocalDetailLayerDef >(*(std::vector<CEngineLocalDetailLayerDef,std::allocator<CEngineLocalDetailLayerDef> >*)(reinterpret_cast<char*>(this) + 0x3c)); }
