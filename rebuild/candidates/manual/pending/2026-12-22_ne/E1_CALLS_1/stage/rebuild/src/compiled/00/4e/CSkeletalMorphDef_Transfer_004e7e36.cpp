// Leaf: ?Transfer@CSkeletalMorphDef@@UAEXAAVCPersistContext@@@Z
namespace std { template <class T1> class allocator; }
namespace std { template <class T1, class T2> class vector; }
class CDefString;
class CPersistContext { public: template <class T1> void TransferVector(std::vector< T1 ,std::allocator< T1 > >&); };
struct CSkeletalMorphDef { char pad[0x28 - 4]; virtual void Transfer(CPersistContext& ctx); };   // the vptr takes +0x00
void CSkeletalMorphDef::Transfer(CPersistContext& ctx){ ((CPersistContext*)&ctx)->TransferVector< CDefString >(*(std::vector<CDefString,std::allocator<CDefString> >*)(reinterpret_cast<char*>(this) + 0x28)); }
// Stand-in (owner rule 2026-11-05): the real method on a stand-in class named after the real class (retail ?Transfer@CSkeletalMorphDef@@UAEXAAVCPersistContext@@@Z); evidence: RTTI vtable slot + PDB name set.
