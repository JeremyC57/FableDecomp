#include <cstdio>

enum ETCInterfaceType { ETC_DUMMY = 0 };

// wfr3 C22: the row's interface-4 component is CTCHeroStats (?SetMorality@CTCHeroStats@@QAEXJ@Z, retail 0x0057C2E6); this test-local
// mock (morality +0x28) was the CGSIPicklockMoralityStats stand-in.
class CTCHeroStats
{
public:
    void SetMorality(long morality);

    unsigned char m_Pad00[0x28];
    long          m_Morality;
};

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
    unsigned char m_Pad00[0x20];
    unsigned char m_Flags20;
    unsigned char m_Pad21[0x23];
    CInterfaceMap m_InterfaceMap44;
    unsigned char m_Pad4C[0x45];
    unsigned char m_Flags91;
};

struct CPicklockMoralityDefinition
{
    unsigned char m_Pad00[0xe8];
    long          m_Change;
};

struct CDefinitionManagerOverlay
{
    unsigned char                m_Pad00[0xdc];
    CPicklockMoralityDefinition* m_Definition;
};
class CGameDefinitionManager : public CDefinitionManagerOverlay { public: static CGameDefinitionManager& __fastcall Get(); };   // 0x0044C6B0 ?Get@CGameDefinitionManager@@SIAAV1@XZ

class CGameScriptInterfaceLayout
{ public:
    unsigned char m_Pad00[0x14];
    void*         m_Field14;
};

static CThingOverlay* g_thing = 0;
static void* g_resolve_a_input = 0;
static CDefinitionManagerOverlay g_definition_manager = {};
static CPicklockMoralityDefinition g_definition = {};
static unsigned long g_definition_calls = 0;
static CTCHeroStats* g_set_stats = 0;
static long g_set_value = 0;
static unsigned long g_set_calls = 0;
static CKeyPairEntry* g_lower_bound_result = 0;
static CInterfaceMap* g_observed_map = 0;
static ETCInterfaceType g_observed_key = ETC_DUMMY;

class CPlayer;
class CPlayerManager { public: CPlayer& GetMainPlayer(); };   // 0x00449970, called by the row
// NF335: the landed test used a literal address here; `this` / the player reference now point at real, zero-initialised storage
// (the row and the stub read none of it), so no member is called and no reference is bound through an invalid pointer.
static unsigned long g_mainPlayerStorage[4];
CPlayer& CPlayerManager::GetMainPlayer()
{
    g_resolve_a_input = this;
    return *(CPlayer*)g_mainPlayerStorage;
}

class CThingPlayerCreature;
class CPlayer { public: CThingPlayerCreature* GetPControlledCreature() const; };   // the retail accessor 0x00487DC0 the source binds (Ego_r.pdb spelling)
CThingPlayerCreature* CPlayer::GetPControlledCreature() const
{
    return (CThingPlayerCreature*)g_thing;
}

CGameDefinitionManager& __fastcall CGameDefinitionManager::Get() {
    ++g_definition_calls;
    return *(CGameDefinitionManager*)(&g_definition_manager);
}

const ETCInterfaceType kTargetType = (ETCInterfaceType)4;

CKeyPairEntry* CInterfaceMap::LowerBound(const ETCInterfaceType& key)
{
    g_observed_map = this;
    g_observed_key = key;
    return g_lower_bound_result;
}

void CTCHeroStats::SetMorality(long morality)
{
    g_set_stats = this;
    g_set_value = morality;
    ++g_set_calls;
    m_Morality = morality;
}

// NF335 (NF324 Q2): the row now defines the PDB member CGameScriptInterface::ChangeHeroMoralityDueToPicklock
// (?ChangeHeroMoralityDueToPicklock@CGameScriptInterface@@UBEXXZ).
// The test calls it qualified through a pointer to this declaration-only model, cast from the test's object:
// no body and never constructed, so the test emits no vftable and no copy of the row's symbol.
class CGameScriptInterface { public:
    virtual void ChangeHeroMoralityDueToPicklock() const;
};

static void ResetObservations()
{
    g_resolve_a_input = 0;
    g_definition_calls = 0;
    g_set_stats = 0;
    g_set_value = 0;
    g_set_calls = 0;
    g_lower_bound_result = 0;
    g_observed_map = 0;
    g_observed_key = ETC_DUMMY;
}

static int Fail(const char* message)
{
    std::printf("CGameScriptInterface_0089a0e0_TEST FAIL: %s\n", message);
    return 1;
}

int main()
{
    CGameScriptInterfaceLayout gsi = {};
    CThingOverlay hero = {};
    CTCHeroStats foundStats = {};
    CTCHeroStats endStats = {};
    CKeyPairEntry foundEntry = {};
    CKeyPairEntry greaterEntry = {};
    CKeyPairEntry endEntry = {};

    gsi.m_Field14 = (void*)0x1234;
    g_definition_manager.m_Definition = &g_definition;
    hero.m_InterfaceMap44._M_finish = &endEntry;
    foundEntry.second = (CTCBase*)(&foundStats);
    endEntry.second = (CTCBase*)(&endStats);

    ResetObservations();
    g_thing = 0;
    ((CGameScriptInterface*)(&gsi))->CGameScriptInterface::ChangeHeroMoralityDueToPicklock();
    if (g_set_calls != 0 ||
        g_definition_calls != 0 ||
        g_resolve_a_input != (void*)0x1234)
        return Fail("null hero guard");

    ResetObservations();
    g_thing = &hero;
    hero.m_Flags91 = 1;
    hero.m_Flags20 = 0x10;
    ((CGameScriptInterface*)(&gsi))->CGameScriptInterface::ChangeHeroMoralityDueToPicklock();
    if (g_set_calls != 0 || g_definition_calls != 0)
        return Fail("dead hero guard");

    ResetObservations();
    hero.m_Flags91 = 0;
    hero.m_Flags20 = 0;
    ((CGameScriptInterface*)(&gsi))->CGameScriptInterface::ChangeHeroMoralityDueToPicklock();
    if (g_set_calls != 0 || g_definition_calls != 0)
        return Fail("missing HeroStats capability");

    ResetObservations();
    hero.m_Flags20 = 0x10;
    foundEntry.first = (ETCInterfaceType)4;
    foundStats.m_Morality = 25;
    g_definition.m_Change = -4;
    g_lower_bound_result = &foundEntry;
    ((CGameScriptInterface*)(&gsi))->CGameScriptInterface::ChangeHeroMoralityDueToPicklock();
    if (g_set_calls != 1 ||
        g_set_stats != &foundStats ||
        g_set_value != 21 ||
        g_definition_calls != 1 ||
        g_observed_map != &hero.m_InterfaceMap44 ||
        (int)g_observed_key != 4)
        return Fail("exact HeroStats picklock change");

    ResetObservations();
    greaterEntry.first = (ETCInterfaceType)5;
    greaterEntry.second = (CTCBase*)(&foundStats);
    endStats.m_Morality = 8;
    g_definition.m_Change = -6;
    g_lower_bound_result = &greaterEntry;
    ((CGameScriptInterface*)(&gsi))->CGameScriptInterface::ChangeHeroMoralityDueToPicklock();
    if (g_set_stats != &endStats || g_set_value != 2)
        return Fail("greater-key sentinel");

    ResetObservations();
    endStats.m_Morality = -3;
    g_definition.m_Change = 7;
    g_lower_bound_result = &endEntry;
    ((CGameScriptInterface*)(&gsi))->CGameScriptInterface::ChangeHeroMoralityDueToPicklock();
    if (g_set_stats != &endStats || g_set_value != 4)
        return Fail("direct sentinel");

    std::printf("CGameScriptInterface_0089a0e0_TEST PASS\n");
    return 0;
}
