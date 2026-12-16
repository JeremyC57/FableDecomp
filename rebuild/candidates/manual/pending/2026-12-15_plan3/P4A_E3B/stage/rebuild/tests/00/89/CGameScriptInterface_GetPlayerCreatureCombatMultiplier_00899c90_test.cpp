#include <cstdio>

enum ETCInterfaceType { ETC_DUMMY = 0 };

class CTCBase;
namespace std { template <class T1, class T2> struct pair { T1 first; T2 second; }; }   // STLport 4.6 <utility>
template <class K, class V> class CKeyPairCompareLess;
template <class K, class V, class TCompare> class CVectorMap;
typedef std::pair<ETCInterfaceType, CTCBase*> CKeyPair;

template <> class CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > { public:
    CKeyPair* m_pBegin;
    CKeyPair* m_pEnd;
    const CKeyPair* LowerBound(const ETCInterfaceType& pKey) const;
};

struct CThingOverlay
{
    unsigned char m_Pad00[0x2c];
    unsigned int  m_Flags2C;
    unsigned char m_Pad30[0x14];
    CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> >    m_InterfaceMap44;
    unsigned char m_Pad4C[0x45];
    unsigned char m_Flags91;
};

// P4A_E3B: the row defines the virtual ?GetPlayerCreatureCombatMultiplier@CGameScriptInterface@@UBEJXZ; this probe declares it virtual (the
//   same spelling), so the vptr takes +0x00 and PlayerManager stays at +0x14. The test calls it non-virtually on a zeroed buffer (no
//   constructor, no vftable needed) and links the row object.
class CGameScriptInterface
{ public:
    virtual long GetPlayerCreatureCombatMultiplier() const;
    unsigned char m_Pad04[0x10];
    void*         m_Field14;
};

static CThingOverlay* g_thing = 0;
static void* g_resolveA_in = 0;
static void* g_target_iface = 0;
static long  g_target_ret = 0;

class CPlayer;
class CPlayerManager { public: CPlayer& GetMainPlayer(); };   // 0x00449970, called by the row
CPlayer& CPlayerManager::GetMainPlayer()
{
    g_resolveA_in = this;
    return *(CPlayer*)0xAAAA;
}

class CThingPlayerCreature;
class CPlayer { public: CThingPlayerCreature* GetPControlledCreature() const; };   // the retail accessor 0x00487DC0 the source binds (Ego_r.pdb spelling)
CThingPlayerCreature* CPlayer::GetPControlledCreature() const
{
    return (CThingPlayerCreature*)g_thing;
}

// NF446: the callee is bound by its PDB spelling ?GetExperiencePickUpMultiplier@CTCHeroExperience@@QBEJXZ (retail 0x006D6570); the row's
//   bodiless declaration, verbatim, and a recording definition.
class CTCHeroExperience { public: long GetExperiencePickUpMultiplier() const; };
long CTCHeroExperience::GetExperiencePickUpMultiplier() const
{
    g_target_iface = (void*)this;
    return g_target_ret;
}

const ETCInterfaceType kTargetType = (ETCInterfaceType)0x68;

static CKeyPair g_entries[4];

const CKeyPair* CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> >::LowerBound(const ETCInterfaceType& pKey) const
{
    for (CKeyPair* p = m_pBegin; p != m_pEnd; ++p)
        if ((int)p->first >= (int)pKey)
            return p;
    return m_pEnd;
}

static long CGameScriptInterface_GetPlayerCreatureCombatMultiplier(const CGameScriptInterface* self)
{
    return self->CGameScriptInterface::GetPlayerCreatureCombatMultiplier();
}
static double g_gsi[(sizeof(CGameScriptInterface) + 7) / 8];

int main()
{
    CGameScriptInterface& gsi = *(CGameScriptInterface*)g_gsi;
    for (int i = 0; i < (int)sizeof(gsi); ++i)
        ((unsigned char*)&gsi)[i] = 0;
    gsi.m_Field14 = (void*)0x1234;

    g_thing = 0;
    if (CGameScriptInterface_GetPlayerCreatureCombatMultiplier(&gsi) != 1)
    { std::printf("FAIL null\n"); return 1; }

    static CThingOverlay thing;
    for (int i = 0; i < (int)sizeof(thing); ++i)
        ((unsigned char*)&thing)[i] = 0;
    g_thing = &thing;

    thing.m_Flags91 = 0x01;
    thing.m_Flags2C = 0x100;
    if (CGameScriptInterface_GetPlayerCreatureCombatMultiplier(&gsi) != 1)
    { std::printf("FAIL dead\n"); return 1; }

    thing.m_Flags91 = 0x00;
    thing.m_Flags2C = 0;
    if (CGameScriptInterface_GetPlayerCreatureCombatMultiplier(&gsi) != 1)
    { std::printf("FAIL capability\n"); return 1; }

    thing.m_Flags2C = 0x100;
    g_entries[0].first = (ETCInterfaceType)0x10;
    g_entries[0].second = (CTCBase*) (void*)0x11;
    g_entries[1].first = (ETCInterfaceType)0x68;
    g_entries[1].second = (CTCBase*) (void*)0x68680000;
    g_entries[2].first = (ETCInterfaceType)0x90;
    g_entries[2].second = (CTCBase*) (void*)0x99;
    thing.m_InterfaceMap44.m_pBegin = &g_entries[0];
    thing.m_InterfaceMap44.m_pEnd = &g_entries[3];
    g_target_ret = 37;

    long r = CGameScriptInterface_GetPlayerCreatureCombatMultiplier(&gsi);
    if (r != 37 || g_target_iface != (void*)0x68680000 ||
        g_resolveA_in != (void*)0x1234)
    { std::printf("FAIL found r=%ld iface=%p\n", r, g_target_iface); return 1; }

    g_entries[1].first = (ETCInterfaceType)0x70;
    g_entries[1].second = (CTCBase*) (void*)0x70;
    g_entries[3].first = (ETCInterfaceType)0;
    g_entries[3].second = (CTCBase*) (void*)0xEEEE;
    g_target_iface = 0;
    g_target_ret = 41;
    r = CGameScriptInterface_GetPlayerCreatureCombatMultiplier(&gsi);
    if (r != 41 || g_target_iface != (void*)0xEEEE)
    { std::printf("FAIL sentinel r=%ld iface=%p\n", r, g_target_iface); return 1; }

    std::printf("CGameScriptInterface_00899c90_TEST PASS\n");
    return 0;
}
