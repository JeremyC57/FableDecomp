// NParticleEngine::CPSCManager::RegisterPSC(const CCharString& name, const CRegisteredPSCInfo& info) -- add one particle-system component class to the manager's vector map (CVectorMap<CCharString, CRegisteredPSCInfo>::Insert expanded: append the {name, info} pair and mark the map dirty at +0xd)
// Leaf: ?RegisterPSC@CPSCManager@NParticleEngine@@IAEXABVCCharString@@ABVCRegisteredPSCInfo@2@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AF2910, length 91 bytes (+5 int3 padding).
// Identity: Ego_r.pdb (0x00AB5C10) and FableWin.pdb (0x02F10180)
//   ?RegisterPSC@CPSCManager@NParticleEngine@@IAEXABVCCharString@@ABVCRegisteredPSCInfo@2@@Z; its one caller is
//   CPSCManager::RegisterPSCs (0x00AF8170), ten calls with the manager as `this`. The byte-identical 0x00AF3A40 (next to the pair vector's
//   push_back 0x00AF39C0) is the map's own Insert (FableWin ?Insert@?$CVectorMap@VCCharString@@VCRegisteredPSCInfo@NParticleEngine@@...),
//   expanded here because RegisteredPSCs sits at +0.
// Callees: CCharString::CCharString(const CCharString&) @ 0x0099EC30, the pair vector's push_back @ 0x00AF39C0,
//   CCharString::~CCharString @ 0x0099EAE0.
// Layout (Ego_r.pdb): CPSCManager { CVectorMap<CCharString, CRegisteredPSCInfo> RegisteredPSCs +0 (vector +0, Compare +0xc, Dirty +0xd) };
//   CRegisteredPSCInfo = { AllocFunc +0, EPSCType ComponentType +4, CCharString GUIName +8 } (12 bytes).
// Shape: the 20-byte pair temporary is built by an inline pair constructor: the out-of-line CCharString key copy, then
//   the info's implicit copy constructor (two dwords through ecx/edx, the argument advanced by 8 for its own CCharString
//   copy); inner scope so the two string destructors (info first, key second) precede the Dirty store.
namespace std { template <class, class> struct pair; }
class CCharString { public:
    void* m_pData;
    CCharString(const CCharString& other);   // 0x0099EC30
    ~CCharString();                          // 0x0099EAE0
};

namespace NParticleEngine {

class CPSCBase;
typedef CPSCBase* (__fastcall *PSCAllocFunc)();
enum EPSCType { PSC_TYPE_0, PSC_TYPE_1, PSC_TYPE_2, PSC_TYPE_3, PSC_TYPE_4 };

class CRegisteredPSCInfo { public:
    PSCAllocFunc AllocFunc;        // +0x00
    EPSCType     ComponentType;    // +0x04
    CCharString  GUIName;          // +0x08
};

}

namespace std {  template <> struct pair<class CCharString, class NParticleEngine::CRegisteredPSCInfo> {           // std::pair<CCharString, NParticleEngine::CRegisteredPSCInfo> (20 bytes)
    CCharString first;
    NParticleEngine::CRegisteredPSCInfo second;
    pair(const CCharString& key, const NParticleEngine::CRegisteredPSCInfo& value) : first(key), second(value) { }
}; } typedef std::pair<class CCharString, class NParticleEngine::CRegisteredPSCInfo> SNamedEntryPair;

namespace std { template <class, class> struct pair; template <class> class allocator; template <class, class> class vector; template <> class vector<struct std::pair<class CCharString, class NParticleEngine::CRegisteredPSCInfo>, class std::allocator<struct std::pair<class CCharString, class NParticleEngine::CRegisteredPSCInfo> > > { public:
    SNamedEntryPair* m_pFirst;
    SNamedEntryPair* m_pLast;
    SNamedEntryPair* m_pEnd;
    void push_back(const SNamedEntryPair& pair);   // 0x00AF39C0
}; } typedef std::vector<struct std::pair<class CCharString, class NParticleEngine::CRegisteredPSCInfo>, class std::allocator<struct std::pair<class CCharString, class NParticleEngine::CRegisteredPSCInfo> > > SNamedEntryPairVector;

namespace NParticleEngine {

class CPSCManager { public:
    SNamedEntryPairVector RegisteredPSCs;   // +0x00 CVectorMap<CCharString, CRegisteredPSCInfo>: the vector
    unsigned char Compare;                   // +0x0c (empty CKeyPairCompareLess)
    bool          Dirty;                     // +0x0d
protected:
    void RegisterPSC(const CCharString& name, const CRegisteredPSCInfo& info);
};

void CPSCManager::RegisterPSC(const CCharString& name, const CRegisteredPSCInfo& info)
{
    {
        SNamedEntryPair pair(name, info);
        RegisteredPSCs.push_back(pair);
    }
    Dirty = true;
}

}
