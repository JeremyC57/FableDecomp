// Leaf: ?Transfer@CMultiStaticMeshDef@@UAEXAAVCPersistContext@@@Z
namespace std { template <class T1> class allocator; }
namespace std { template <class T1, class T2> class vector; }
class CMultiStaticMeshEntryDef;
class CPersistContext { public: template <class T1> void TransferVectorOfSubComponents(std::vector< T1 ,std::allocator< T1 > >&); };
struct CMultiStaticMeshDef { char pad[0x28 - 4]; virtual void Transfer(CPersistContext& ctx); };   // the vptr takes +0x00
void CMultiStaticMeshDef::Transfer(CPersistContext& ctx){ ((CPersistContext*)&ctx)->TransferVectorOfSubComponents< CMultiStaticMeshEntryDef >(*(std::vector<CMultiStaticMeshEntryDef,std::allocator<CMultiStaticMeshEntryDef> >*)(reinterpret_cast<char*>(this) + 0x28)); }
// Stand-in (owner rule 2026-11-05): the real method on a stand-in class named after the real class (retail ?Transfer@CMultiStaticMeshDef@@UAEXAAVCPersistContext@@@Z); evidence: RTTI vtable slot + PDB name set.
