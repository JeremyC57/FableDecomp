// Leaf: ?Transfer@CHeroSuitDef@@UAEXAAVCPersistContext@@@Z
// Size mode: 0x004E55F1 is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
namespace std { template <class T1, class T2> struct pair; }
namespace std { template <class T1> class allocator; }
namespace std { template <class T1> struct less; }
namespace std { template <class T1, class T2, class T3, class T4> class map; }
enum EClothingSuitPart { EClothingSuitPart_Force32 = 0x7fffffff };
class CPersistContext { public: template <class T1, class T2> void TransferMap(std::map< T2 , T1 ,std::less< T2 >,std::allocator<std::pair< T2 const, T1 > > >&); };
struct CHeroSuitDef { char pad[0x28 - 4]; virtual void Transfer(CPersistContext& ctx); };   // the vptr takes +0x00
void CHeroSuitDef::Transfer(CPersistContext& ctx){ ((CPersistContext*)&ctx)->TransferMap< long,EClothingSuitPart >(*(std::map<EClothingSuitPart,long,std::less<EClothingSuitPart>,std::allocator<std::pair<EClothingSuitPart const,long> > >*)(reinterpret_cast<char*>(this) + 0x28)); }
// Stand-in (owner rule 2026-11-05): the real method on a stand-in class named after the real class (retail ?Transfer@CHeroSuitDef@@UAEXAAVCPersistContext@@@Z); evidence: RTTI vtable slot + PDB name set.
