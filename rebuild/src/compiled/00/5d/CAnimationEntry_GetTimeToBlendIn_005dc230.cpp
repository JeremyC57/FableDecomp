// CAnimationEntry::GetTimeToBlendIn(CThing* thing) -- the transition-in time component value, scaled by bullet time when the thing is affected by it
// Leaf: ?GetTimeToBlendIn@CAnimationEntry@@QBEJABVCThing@@@Z
// Naming (NF544, 2026-11-30): Ego_r.pdb / FableWin.pdb, the spelling engine/CAnimationEntry.h declares (NF533-1); the thing is a const
//   reference (was a pointer; R489-3: only dereferenced for the const IsAffectedByBulletTime). Unit 005dc230 with its binders 0x00861A80,
//   0x008D6CB0, 0x008D6E80, 0x008D6F20, 0x008D6DA0, 0x00862780, 0x006929C0, 0x008D6FF0, 0x008D70A0, 0x008D8B00, 0x008D8DD0 (F541-3). Was
//   ?GetTimeToBlendIn@CAnimationEntry@@QBEJPAVCThing@@@Z.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005DC230, length 88 bytes (+ int3 padding).
// Callees: CAnimationEntry::GetTransitionInTimeComponent(T**) @ 0x005E0280 (writes the component of type 1 from
// the entry's map, or the default one, through its out pointer -- the slot is re-read after the call), CThing::IsAffectedByBulletTime()
// @ 0x004C9920, CBulletTime::GetTimeScale() @ 0x004C5FA0 (float), __ftol2 @ 0x00BFEA70.
// Globals: the application object @ 0x013B86A0 (+0x24 game, +0x68 bullet time).
// Shape: the inline getter's out-pointer local lives in the single frame slot (`push ecx`); the component's
// value (+0x08) is read into esi and spilled to the SAME slot (the getter's local is out of scope) because `fimul dword ptr [esp+4]` wants
// the integer in memory; `(long)(scale * time)` goes through __ftol2. The unscaled value returns in eax.
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATEACCESS
#include "engine/CThing.h"

// The bullet-time controller hanging off the game object (+0x68): a pointer at +0x04 and an "active" byte
// at +0x0c decide whether the time scale applies; GetTimeScale() @ 0x004C5FA0 returns the x87 multiplier.
struct CBulletTime {
    unsigned char _pad0[4];
    void* m_pController;                        // +0x04
    unsigned char _pad1[4];
    bool m_active;                              // +0x0c
    bool IsActive() const { return m_active || m_pController != 0; }
};

class CGame { public:
    unsigned char _pad[0x68];
    CBulletTime* m_pBulletTime;                 // +0x68
};

struct CApplication {
    unsigned char _pad[0x24];
    CGame* m_pGame;                             // +0x24
};

extern CApplication* g_pApplication;            // 0x013B86A0

class CAnimComponentTransitionInTime { public:
    unsigned char _pad[8];                      // vptr, ref count
    long TransitionInTime;                      // +0x08
};

// Naming (NF442 gen, 2026-11-25): callee-only rebind of this row's calls to their PDB spellings (T1 tracker; the target
//   self rows' Leaf / PDB name sets), through a bodiless declaration (no layout; rulings r2/r3):
//   0x005E0280 ??$GetComponent@VCAnimComponentTransitionInTime@@@CAnimationEntry@@QBEXPAPBVCAnimComponentTransitionInTime@@@Z (was ?GetTransitionInTimeComponent@CAnimationEntry@@QBEXPAPAVCAnimComponentTransitionInTime@@@Z)
class CAnimationEntry { public:
    long BankIndex;                             // +0x00
    long AnimName;                              // +0x04 CDefString
    long GroupName;                             // +0x08 CDefString
    void* Components;                           // +0x0c CIVCountedPointer<CAnimComponentMap>
    long GetAnimationTransitionInTime() const      // the inline getter: its out-pointer local dies with it
    {
        CAnimComponentTransitionInTime* pComponent;
        reinterpret_cast<const CAnimationEntry*>(this)->GetComponent<CAnimComponentTransitionInTime>((CAnimComponentTransitionInTime const**)(&pComponent));
        return pComponent->TransitionInTime;
    }
    long GetTimeToBlendIn(const CThing& thing) const;
 public: template <class T1> void GetComponent(T1 const**) const; };

// Naming (NF438 gen, 2026-11-25): callee-only rebind of this row's calls to their PDB spellings (T1 tracker; the target
//   self rows' Leaf / PDB name sets), through a bodiless declaration (no layout; rulings r2/r3):
//   0x004C5FA0 ?GetBulletTimeSlowdownMultiplier@CBulletTimeManager@@QBEMXZ (was ?GetTimeScale@CBulletTime@@QAEMXZ)
class CBulletTimeManager { public: float GetBulletTimeSlowdownMultiplier() const; };
long CAnimationEntry::GetTimeToBlendIn(const CThing& thing) const
{
    long time = GetAnimationTransitionInTime();
    if (thing.IsAffectedByBulletTime()) {
        CBulletTime* bulletTime = g_pApplication->m_pGame->m_pBulletTime;
        if (bulletTime->IsActive())
            return (long)(reinterpret_cast<const CBulletTimeManager*>(bulletTime)->GetBulletTimeSlowdownMultiplier() * time);
    }
    return time;
}