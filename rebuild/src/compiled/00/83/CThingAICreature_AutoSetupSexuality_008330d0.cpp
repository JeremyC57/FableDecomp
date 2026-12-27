// CThingAICreature::AutoSetupSexuality(float maleChance) -- decide whether the creature can be courted and married: a female with interfaces 0x4F and 0xD7 can; a male can when he has a talk component voiced "AM3" and a random roll comes in under the chance; a courtable creature without a wife component gets a CTCWife
// Leaf: ?AutoSetupSexuality@CThingAICreature@@QAEXM@Z
// Plan phase 2 (2026-11-04), CVectorMap wave (stand-in map): the local stand-in map class (and its same-TU LowerBound body) replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<ETCInterfaceType,CTCBase*,CKeyPairCompareLess<..> > derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D; the same-TU noinline LowerBound is the header's); entries read as pair first/second, the map end through end(). Spellings unified: 004365b0: ?LowerBound@CInterfaceMap@@QBEPBUSEntry@1@PBJ@Z -> ?LowerBound@?$CVectorMap@W4ETCInterfaceType@@PAVCTCBase@@V?$CKeyPairCompareLess@W4ETCInterfaceType@@PAVCTCBase@@@@@@QBEPBU?$pair@W4ETCInterfaceType@@PAVCTCBase@@@std@@ABW4ETCInterfaceType@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008330D0, length 340 bytes (`ret 4`, no frame pointer; Ego_r.pdb
//   `?AutoSetupSexuality@CThingAICreature@@QAEXM@Z`).
// Callees: CThingCreatureBase::GetSex() const 0x00661FF0 (as landed; manifest "CPixelShader::CountReferences" propagated);
//   CVectorMap LowerBound const 0x004365B0 (inlined const GetTC, interface 0xF = CTCTalk); CCharString(const CCharString&)
//   0x0099EC30 and ~CCharString 0x0099EAE0; Compare(const char*, const char*) 0x00411570 (__fastcall, the inlined CCharString
//   equality, as landed); CThing::GetPWorldSeed() const 0x004C7AE0 (NF155: Ego_r / FableWin, protected); GFFloatRandom(float, unsigned long*) 0x004978A0
//   (__fastcall); CCharString(const char*, long) 0x0099EBF0; CThing::AddTC(const CCharString&, bool, CTCParamsBase*)
//   0x004C9D60 (as landed).
// Data: g_CCharString_013bab2c = "AM3" (0x013BAB2C, landed static initialiser); "CTCWife" 0x0123A700.
// Layout: retail CThing interface bitset +0x20 (0xF = bit 15 of +0x20, 0x4F = bit 15 of +0x28, 0xD7 = bit 23 of +0x38),
//   interface map +0x44; CThingAICreature bitfield run +0x1C8 (as the landed constructor 0x00831F80: CanBeCourted is bit 3
//   and CanBeMarried bit 4 of +0x1C9); CTCTalk DialogueVoice +0x38 (Ego_r.pdb = retail).
// Shape: GetSex() is called once per test (`== female`, else `== male`); the male verdict is one bool built from
//   `GetInterface(&talk, 0xF) && talk->GetDialogueVoice() == "AM3" && roll < chance` (the out-parameter lookup leaves the
//   component in eax; the voice is a by-value copy, a conditionally constructed temporary with its frame flag, which
//   shares its word with the lookup key thanks to a same-TU const LowerBound stand-in) and then written to both bits
//   through an if/else of constant stores (VC7.1 merges them into `or al,18h` / `and al,0E7h`; `a = b = v` inserts each
//   bit); CCharString's inline operator== is `__forceinline`; the "CTCWife" name is a block-scoped named local (built in
//   the dead argument slot before the AddTC pushes).
#include "fable_compiler.h"
class CTCBase;
class CCharStringData { public:
    const char*   m_pData;                              // +0x00
    unsigned long m_length;                             // +0x04
};
long __fastcall Compare(const char* a, const char* b);  // 0x00411570
class CCharString {
public:
    CCharStringData* PStringData;
    CCharString(const char* text, long length = -1);    // 0x0099EBF0
    CCharString(const CCharString& other);              // 0x0099EC30
    ~CCharString();                                     // 0x0099EAE0
    FABLE_FORCEINLINE bool operator==(const CCharString& other) const
    {
        if (PStringData == other.PStringData)
            return true;
        if (PStringData && other.PStringData && PStringData->m_length == other.PStringData->m_length)
            return Compare(PStringData->m_pData, other.PStringData->m_pData) ? false : true;
        return false;
    }
};
// Naming (NF481 gen): 0x013BAB2C ?MarriageEnabledMaleVoice@CTCWife@@2VCCharString@@B (was ?g_CCharString_013bab2c@@3VCCharString@@A, DATA)
class CTCWife { public: static CCharString const MarriageEnabledMaleVoice; };  /* NF481: PDB declaration (bodiless, r3) */              // 0x013BAB2C ("AM3")

float __fastcall GFFloatRandom(float range, unsigned long* seed);   // 0x004978A0

enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;
class CTCTalk { public:                                        // interface 0xF
    unsigned char _pad00[0x38];
    CCharString   DialogueVoice;                        // +0x38
    CCharString GetDialogueVoice() const { return DialogueVoice; }
};
class CTCParamsBase;
enum ESex { SEX_NONE = 0, SEX_MALE = 1, SEX_FEMALE = 2 };

class CThing
{
public:
    virtual void v00();
public:
    CTCBase* AddTC(const CCharString&, bool, const CTCParamsBase*);   // 0x004C9D60
protected:
    // NF155 (q4259): Ego_r.pdb / FableWin.pdb ?GetPWorldSeed@CThing@@IBEPAKXZ (protected const, out of line at 0x004C7AE0, engine/CThing.h);
    // was declared on CThingAICreature as GetRandomSeed.
    unsigned long* GetPWorldSeed() const;               // 0x004C7AE0
};
class CThingPhysical : public CThing
{
public:
};
class CThingGameObject : public CThingPhysical
{
public:
};
class CThingCreatureBase : public CThingGameObject
{
public:
    ESex GetSex() const;                                // 0x00661FF0
};

class CThingAICreature : public CThingCreatureBase {
public:
    unsigned char _pad04[0x20 - 0x04];
    unsigned long m_presentBits[9];                     // +0x20 interface-present bitset
    CInterfaceMap m_interfaces;                         // +0x44
    unsigned char _pad54[0x174];
    bool PerformingVillageTaskFlag : 1;                 // +0x1c8
    bool AISuspended : 1;
    bool HasInformation : 1;
    bool WanderWithInformation : 1;
    bool WaveWithInformation : 1;
    bool ContinueAIWithInformation : 1;
    bool ImmuneToAttack : 1;
    bool EnableCreatureAutoPlacing : 1;
    bool AllowedToFollowHero : 1;                       // +0x1c9
    bool RegionFollowingOverriddenFromScript : 1;
    bool RespondingToFollowAndWait : 1;
    bool CanBeCourted : 1;                              // +0x1c9 bit 3
    bool CanBeMarried : 1;                              // +0x1c9 bit 4
    unsigned long HasTC(long interfaceType) const { return m_presentBits[interfaceType >> 5] & (1UL << (interfaceType & 31)); }
    template <class T> FABLE_FORCEINLINE bool GetInterface(const T** ppOut, long interfaceType) const
    {
        if (m_presentBits[interfaceType >> 5] & (1UL << (interfaceType & 31))) {
            long type = interfaceType;
            const CInterfaceMap* map = &m_interfaces;
            const CInterfaceMap::value_type* it = map->LowerBound((const ETCInterfaceType&)type);
            if (it == map->end() || interfaceType < it->first)
                it = map->end();
            *ppOut = (const T*)it->second;
            return true;
        }
        return false;
    }
    void AutoSetupSexuality(float maleChance);
};

void CThingAICreature::AutoSetupSexuality(float maleChance)
{
    if (GetSex() == SEX_FEMALE) {
        if (HasTC(0x4f) && HasTC(0xd7)) {
            CanBeCourted = true;
            CanBeMarried = true;
        }
    } else if (GetSex() == SEX_MALE) {
        const CTCTalk* talk;
        bool marriageable = GetInterface(&talk, 0xf) && talk->GetDialogueVoice() == const_cast<CCharString&>(CTCWife::MarriageEnabledMaleVoice) &&
                            GFFloatRandom(1.0f, GetPWorldSeed()) < maleChance;
        if (marriageable) {
            CanBeCourted = true;
            CanBeMarried = true;
        } else {
            CanBeCourted = false;
            CanBeMarried = false;
        }
    }
    if (CanBeCourted && !HasTC(0xd7)) {
        CCharString wifeName("CTCWife");
        AddTC(wifeName, false, 0);
    }
}