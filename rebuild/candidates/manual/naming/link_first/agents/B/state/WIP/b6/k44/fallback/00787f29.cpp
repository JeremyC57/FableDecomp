// CTCMeleeTrap::InitialiseStrikeAnimation(const CAnimationEntry& entry) -- clear StrikeAnimation, collect the event names of the entry's animation and set StrikeAnimation when one starts with "STRIKE_START_" or is "COMBT_STRIKE_EVENT" / "COMBT_STRIKE_EVENT_2" (the "STRIKE_END_" / "COMBT_STOP" / "COMBT_STOP_2" test is evaluated and discarded)
// Leaf: InitialiseStrikeAnimation
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00787F29, 370 bytes, `ret 4`. Size TU with a frame pointer:
//   `#pragma optimize("y", off)` + `("s", on)` (`leave`), as the landed trap siblings (0x00788555).
//   Ego_r.pdb: `?InitialiseStrikeAnimation@CTCMeleeTrap@@AAEXABVCAnimationEntry@@@Z`.
// Callees: the animation manager getter @ 0x006F90B0 (label "GFGetPreMainMemoryUsed" is propagated: `mov eax,[13BABB4h]`),
//   the manager's event-name query (long, vector<CCharString>&) @ 0x006F9B20 (label "CEnginePrimitiveManager2D
//   AnimatedMeshes::RenderSubPrimitive" is propagated), CTCBase::GetWorld @ 0x00686A70, the world +0x3C object's
//   (long) query @ 0x00A242C0 (result unused; label "CTCInventoryAbilities::GetAbilityLevel" is propagated), strncmp
//   @ 0x00BFEAF8, CBasicString<char>::operator== @ 0x004A93C0 (calls Compare @ 0x00411570), vector<CCharString>::~vector @ 0x00414EA0 (label
//   "CCombatWheel::ResetRings" is propagated).
// Data: CCharString globals 0x013BAC6C "STRIKE_START_", 0x013BAC70 "STRIKE_END_", 0x013BAC78 "COMBT_STRIKE_EVENT",
//   0x013BAC7C "COMBT_STOP", 0x013BAC80 "COMBT_STRIKE_EVENT_2", 0x013BAC84 "COMBT_STOP_2"; "" @ 0x0129AAF4.
// Shape: the animation manager and the world are named locals (retail calls each getter before pushing the arguments);
//   CBasicString<char>::operator== (landed 0x004A93C0) and the Compare it calls (landed 0x00411570) are visible to this unit under
//   their own names as pick-any copies, so VC7.1 knows the equality writes no memory
//   and keeps the name's string block in esi across both `==` calls. The end-marker test is evaluated and discarded,
//   which leaves the last equality stored to a dead byte (`mov [ebp+0Bh],al`).
// Layout: retail CTCMeleeTrap StrikeAnimation +0x61 (PDB +0x6D; the trap base is 12 bytes smaller in retail, as the
//   landed 0x00788555 PlayingContinuous +0x60); CAnimationEntry +0x00 the animation id.
// Name fix (agentNF26, 2026-11-12, FAM09 follow-up): the object binders below now use the PDB object names (Ego_r.pdb + FableWin.pdb
//   `dynamic initializer for '...'`, defining rows named by agentFAM09):
//   0x013BAC6C STRIKE_EVENT_START_IDENTIFIER (global, const; initializer 0x0121E7E0), was g_StrikeStart.
//   0x013BAC78 STRIKE_EVENT_BEGIN_LEGACY (global, const; initializer 0x0121E840), was g_CombatStrikeEvent.
//   0x013BAC80 SECONDARY_STRIKE_EVENT_BEGIN_LEGACY (global, const; initializer 0x0121E880), was g_CombatStrikeEvent2.
//   0x013BAC70 STRIKE_EVENT_END_IDENTIFIER (global, const; initializer 0x0121E800), was g_StrikeEnd.
//   0x013BAC7C STRIKE_EVENT_END_LEGACY (global, const; initializer 0x0121E860), was g_CombatStop.
//   0x013BAC84 SECONDARY_STRIKE_EVENT_END_LEGACY (global, const; initializer 0x0121E8A0), was g_CombatStop2.
#include "fable_compiler.h"
#pragma optimize("y", off)
#pragma optimize("s", on)

extern "C" int __cdecl strncmp(const char* a, const char* b, unsigned int n);   // 0x00BFEAF8

template <class T> class CBasicString {
public:
    T*            PData;                                    // +0x00
    unsigned long StringLength;                             // +0x04
    bool operator==(const CBasicString& other) const;       // 0x004A93C0
protected:
    static long __fastcall Compare(const T* a, const T* b); // 0x00411570
};
template <class T> __declspec(noinline) long __fastcall CBasicString<T>::Compare(const T* a, const T* b)
{
    for (;;) {
        T ca = *a;
        if (ca == 0 && *b == 0)
            return 0;
        T cb = *b;
        if (ca < cb)
            return -1;
        if (ca > cb)
            return 1;
        ++a;
        ++b;
    }
}
template <class T> __declspec(noinline) bool CBasicString<T>::operator==(const CBasicString<T>& other) const
{
    if (StringLength != other.StringLength)
        return false;
    return Compare(PData, other.PData) == 0;
}
class CCharStringData : public CBasicString<char> { public: };
class CCharString { public:
    CCharStringData* PStringData;
    FABLE_FORCEINLINE const char* GetPString() const { return PStringData == 0 ? "" : PStringData->PData; }   // "" = 0x0129AAF4
    FABLE_FORCEINLINE unsigned long Length() const { return PStringData == 0 ? 0 : PStringData->StringLength; }
    FABLE_FORCEINLINE bool StartsWith(const CCharString& prefix) const
    {
        return strncmp(GetPString(), prefix.GetPString(), prefix.Length()) == 0;
    }
    FABLE_FORCEINLINE bool operator==(const CCharString& other) const
    {
        if (PStringData == other.PStringData)
            return true;
        if (PStringData && other.PStringData)
            return *PStringData == *other.PStringData;
        return false;
    }
};
extern const CCharString STRIKE_EVENT_START_IDENTIFIER;                           // 0x013BAC6C
extern const CCharString STRIKE_EVENT_END_IDENTIFIER;                             // 0x013BAC70
extern const CCharString STRIKE_EVENT_BEGIN_LEGACY;                     // 0x013BAC78
extern const CCharString STRIKE_EVENT_END_LEGACY;                            // 0x013BAC7C
extern const CCharString SECONDARY_STRIKE_EVENT_BEGIN_LEGACY;                    // 0x013BAC80
extern const CCharString SECONDARY_STRIKE_EVENT_END_LEGACY;                           // 0x013BAC84

namespace std {
template <class T> class allocator { };
template <class T, class A> class vector {                  // STLport vector<CCharString> (12 bytes)
public:
    T* _M_start;
    T* _M_finish;
    T* _M_end_of_storage;
    vector() : _M_start(0), _M_finish(0), _M_end_of_storage(0) { }
    ~vector();                                              // 0x00414EA0
};
}
typedef std::vector<CCharString, std::allocator<CCharString> > CStringVector;
namespace NAnimationEvents {
class CManager {
public:
    void GetEventNames(unsigned long animation, std::vector<CCharString, std::allocator<CCharString> >& names) const;   // 0x006F9B20
};
CManager& __fastcall GetGameEventManager();                 // 0x006F90B0
}
class C3DAnimationInfo;
class CMeshDataBank { public:
    C3DAnimationInfo const* PeekAnimation(unsigned long a0) const;   // 0x00A242C0 (Ego_r.pdb ?PeekAnimation@CMeshDataBank@@QBEPBVC3DAnimationInfo@@K@Z)
};
struct CAnimationBank {
};
class CWorld { public:
    unsigned char   _pad00[0x3c];
    CAnimationBank* PAnimationBank;                         // +0x3C
};
class CAnimationEntry { public:
    long Animation;                                         // +0x00
};

class CTCBase
{
protected:
    CWorld& GetWorld() const;   // 0x00686A70
};
class CTCTrapBase : public CTCBase
{
public:
};

class CTCMeleeTrap : public CTCTrapBase { public:
    unsigned char _pad00[0x61];
    bool          StrikeAnimation;                          // +0x61
private:
    void InitialiseStrikeAnimation(const CAnimationEntry& entry);
};

void CTCMeleeTrap::InitialiseStrikeAnimation(const CAnimationEntry& entry)
{
    long animation = entry.Animation;
    NAnimationEvents::CManager& manager = NAnimationEvents::GetGameEventManager();
    CStringVector names;
    manager.GetEventNames(animation, names);
    StrikeAnimation = false;
    CWorld* world = (&GetWorld());
    ((CMeshDataBank*)(world->PAnimationBank))->PeekAnimation(entry.Animation);
    for (CCharString* it = names._M_start; it != names._M_finish; ++it) {
        if (it->StartsWith(STRIKE_EVENT_START_IDENTIFIER) || *it == STRIKE_EVENT_BEGIN_LEGACY || *it == SECONDARY_STRIKE_EVENT_BEGIN_LEGACY)
            StrikeAnimation = true;
        else if (it->StartsWith(STRIKE_EVENT_END_IDENTIFIER) || *it == STRIKE_EVENT_END_LEGACY || *it == SECONDARY_STRIKE_EVENT_END_LEGACY) {
        }
    }
}
#pragma optimize("", on)                          // a template instance takes the mode at the end of the unit: speed code, as its home
