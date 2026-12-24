#pragma optimize("s",on)
// Byte-exact reconstruction of COpinionDeedMaskDef::Transfer @ 0x0045e2e9
// Leaf: ?Transfer@COpinionDeedMaskDef@@UAEXAAVCPersistContext@@@Z
// Name fix (NF520, 2026-11-30; HP25 SLOT_NAME_FIXES same_scope, RHP25-5): was the stand-in self ?Transfer@COpinionDeedMaskDef@@QAEXPAVCPersistContext@@@Z
//   (non-virtual, pointer parameter). Ego_r.pdb + FableWin.pdb ?Transfer@COpinionDeedMaskDef@@UAEXAAVCPersistContext@@@Z; retail vftable 0x01233DEC
//   (COpinionDeedMaskDef) slot 18 = this address (rtti-vtables-full.tsv, the only vftable holding it); the landed vftable emitter 0x00456D25
//   binds that spelling at its slot 18. The empty local model takes the vfptr (R488-1: no field to move); pointer -> reference of the same
//   type (R489-3: the body only forwards ctx). The callees keep their HEAD spellings (debt).

struct SubA;   // object at self+0x39
struct SubB;   // object at self+0x3c

// CPersistContext exposes two transfer helpers; each is a default __fastcall
// member (ctx in ecx, object pushed on the stack).
namespace std { template <class T1, class T2> struct pair; }
namespace std { template <class T1> class allocator; }
namespace std { template <class T1> struct less; }
namespace std { template <class T1, class T2, class T3, class T4> class map; }
enum EOpinionDeedType { EOpinionDeedType_Force32 = 0x7fffffff };
class CPersistContext { public: template <class T1, class T2> void TransferMap(std::map< T2 , T1 ,std::less< T2 >,std::allocator<std::pair< T2 const, T1 > > >&); public:
    template <class T> void Transfer(T& value);   // 0x43314a
};

class COpinionDeedMaskDef { public:
    virtual void Transfer(CPersistContext& ctx);
};

void COpinionDeedMaskDef::Transfer(CPersistContext& ctx)
{
    char* base = reinterpret_cast<char*>(this);
    ctx.Transfer(*(bool*)(reinterpret_cast<SubA*>(base + 0x39)));
    ((CPersistContext*)&ctx)->TransferMap< bool,EOpinionDeedType >(*(std::map<EOpinionDeedType,bool,std::less<EOpinionDeedType>,std::allocator<std::pair<EOpinionDeedType const,bool> > >*)(reinterpret_cast<SubB*>(base + 0x3c)));
}