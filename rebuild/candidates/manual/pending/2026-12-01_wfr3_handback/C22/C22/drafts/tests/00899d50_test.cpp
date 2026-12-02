#include <cstdio>

enum ETCInterfaceType { ETC_DUMMY = 0 };

class CTCBase;
namespace std { template <class T1, class T2> struct pair { T1 first; T2 second; }; }
template <class K, class V> class CKeyPairCompareLess;
template <class K, class V, class C> class CVectorMap;
template <> class CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > { public:
    typedef std::pair<ETCInterfaceType, CTCBase*> value_type;
    value_type* _M_start;
    value_type* _M_finish;
    value_type* LowerBound(const ETCInterfaceType& key);    // 0x0040F020 (the row's callee, mocked here)
};
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;
typedef CInterfaceMap::value_type CKeyPairEntry;

struct CThingOverlay
{
    unsigned char m_Pad00[0x2c];
    unsigned int  m_Flags2C;
    unsigned char m_Pad30[0x14];
    CInterfaceMap m_InterfaceMap44;
    unsigned char m_Pad4C[0x45];
    unsigned char m_Flags91;
};

class CGameScriptInterfaceLayout
{ public:
    unsigned char m_Pad00[0x14];
    void*         m_Field14;
};

static CThingOverlay* g_thing = 0;
static void* g_resolveA_in = 0;
static void* g_reset_iface = 0;
static unsigned long g_reset_calls = 0;
static CKeyPairEntry* g_lower_bound_result = 0;
static ETCInterfaceType g_observed_key = ETC_DUMMY;
static CInterfaceMap* g_observed_map = 0;

class CPlayer;
class CPlayerManager { public: CPlayer& GetMainPlayer(); };   // 0x00449970, called by the row
// NF335: the landed test used a literal address here; `this` / the player reference now point at real, zero-initialised storage
// (the row and the stub read none of it), so no member is called and no reference is bound through an invalid pointer.
static unsigned long g_mainPlayerStorage[4];
CPlayer& CPlayerManager::GetMainPlayer()
{
    g_resolveA_in = this;
    return *(CPlayer*)g_mainPlayerStorage;
}

class CThingPlayerCreature;
class CPlayer { public: CThingPlayerCreature* GetPControlledCreature() const; };   // the retail accessor 0x00487DC0 the source binds (Ego_r.pdb spelling)
CThingPlayerCreature* CPlayer::GetPControlledCreature() const
{
    return (CThingPlayerCreature*)g_thing;
}

// wfr3 C22: the row calls the PDB member ?ResetExperiencePickUpMultiplier@CTCHeroExperience@@QAEXXZ (retail 0x006D8770) on the
// interface-0x68 component; mocked here as a declaration-only class (this = the component pointer the row found).
class CTCHeroExperience { public: void ResetExperiencePickUpMultiplier(); };
void CTCHeroExperience::ResetExperiencePickUpMultiplier()
{
    g_reset_iface = this;
    ++g_reset_calls;
}

const ETCInterfaceType kTargetType = (ETCInterfaceType)0x68;

CKeyPairEntry* CInterfaceMap::LowerBound(const ETCInterfaceType& key)
{
    g_observed_map = this;
    g_observed_key = key;
    return g_lower_bound_result;
}

// NF335 (NF324 Q2): the row now defines the PDB member CGameScriptInterface::ResetPlayerCreatureCombatMultiplier
// (?ResetPlayerCreatureCombatMultiplier@CGameScriptInterface@@UBEXXZ).
// The test calls it qualified through a pointer to this declaration-only model, cast from the test's object:
// no body and never constructed, so the test emits no vftable and no copy of the row's symbol.
class CGameScriptInterface { public:
    virtual void ResetPlayerCreatureCombatMultiplier() const;
};

static void ResetObservations()
{
    g_resolveA_in = 0;
    g_reset_iface = 0;
    g_reset_calls = 0;
    g_lower_bound_result = 0;
    g_observed_key = ETC_DUMMY;
    g_observed_map = 0;
}

static int Fail(const char* message)
{
    std::printf("CGameScriptInterface_00899d50_TEST FAIL: %s\n", message);
    return 1;
}

int main()
{
    CGameScriptInterfaceLayout gsi = {};
    CThingOverlay thing = {};
    CKeyPairEntry foundEntry = {};
    CKeyPairEntry greaterEntry = {};
    CKeyPairEntry endEntry = {};

    gsi.m_Field14 = (void*)0x1234;
    thing.m_InterfaceMap44._M_finish = &endEntry;

    ResetObservations();
    g_thing = 0;
    ((CGameScriptInterface*)(&gsi))->CGameScriptInterface::ResetPlayerCreatureCombatMultiplier();
    if (g_reset_calls != 0 || g_resolveA_in != (void*)0x1234)
        return Fail("null hero guard");

    ResetObservations();
    g_thing = &thing;
    thing.m_Flags91 = 1;
    thing.m_Flags2C = 0x100;
    ((CGameScriptInterface*)(&gsi))->CGameScriptInterface::ResetPlayerCreatureCombatMultiplier();
    if (g_reset_calls != 0)
        return Fail("dead hero guard");

    ResetObservations();
    thing.m_Flags91 = 0;
    thing.m_Flags2C = 0;
    ((CGameScriptInterface*)(&gsi))->CGameScriptInterface::ResetPlayerCreatureCombatMultiplier();
    if (g_reset_calls != 0)
        return Fail("missing capability guard");

    ResetObservations();
    thing.m_Flags2C = 0x100;
    foundEntry.first = (ETCInterfaceType)0x68;
    foundEntry.second = (CTCBase*)((void*)0x68680000);
    g_lower_bound_result = &foundEntry;
    ((CGameScriptInterface*)(&gsi))->CGameScriptInterface::ResetPlayerCreatureCombatMultiplier();
    if (g_reset_calls != 1 ||
        g_reset_iface != (void*)0x68680000 ||
        g_observed_map != &thing.m_InterfaceMap44 ||
        (int)g_observed_key != 0x68)
        return Fail("exact component reset");

    ResetObservations();
    greaterEntry.first = (ETCInterfaceType)0x70;
    greaterEntry.second = (CTCBase*)((void*)0x70);
    endEntry.second = (CTCBase*)((void*)0xEEEE);
    g_lower_bound_result = &greaterEntry;
    ((CGameScriptInterface*)(&gsi))->CGameScriptInterface::ResetPlayerCreatureCombatMultiplier();
    if (g_reset_calls != 1 || g_reset_iface != (void*)0xEEEE)
        return Fail("greater-key sentinel");

    ResetObservations();
    g_lower_bound_result = &endEntry;
    ((CGameScriptInterface*)(&gsi))->CGameScriptInterface::ResetPlayerCreatureCombatMultiplier();
    if (g_reset_calls != 1 || g_reset_iface != (void*)0xEEEE)
        return Fail("direct sentinel");

    std::printf("CGameScriptInterface_00899d50_TEST PASS\n");
    return 0;
}
