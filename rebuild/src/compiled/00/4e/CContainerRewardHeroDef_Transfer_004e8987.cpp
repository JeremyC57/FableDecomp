// Leaf: ?Transfer@CContainerRewardHeroDef@@UAEXAAVCPersistContext@@@Z
namespace std { template <class T0, class T1> class vector; }
class CDefIndex;
namespace std { template <class T0> class allocator; }
class CPersistContext { public:   public: template <class T0> void TransferVector(std::vector<CDefIndex, std::allocator<CDefIndex> >&); public: };
struct CContainerRewardHeroDef { char pad[0x28 - 4]; virtual void Transfer(CPersistContext& ctx); };   // the vptr takes +0x00
void CContainerRewardHeroDef::Transfer(CPersistContext& ctx){ ((CPersistContext*)(&ctx))->TransferVector<CDefIndex>(*(std::vector<CDefIndex, std::allocator<CDefIndex> >*)(reinterpret_cast<char*>(this) + 0x28)); }
// Stand-in (owner rule 2026-11-05): the real method on a stand-in class named after the real class (retail ?Transfer@CContainerRewardHeroDef@@UAEXAAVCPersistContext@@@Z); evidence: RTTI vtable slot + PDB name set.
