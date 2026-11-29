// CTCTavernGameSpotTheAddition::GetBestScore() -- the "best score" text from the tavern-game def, followed by the hero's best spot-the-addition time (one decimal) when one has been set
// Leaf: ?GetBestScore@CTCTavernGameSpotTheAddition@@UAE?AVCWideString@@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007D7C80, 212 bytes (`ret 4`, CWideString by hidden pointer);
// CTCTavernGameSpotTheAddition vtable 0x0126F814 slot 43. Ego_r.pdb `?GetBestScore@...@@UAE?AVCWideString@@XZ`.
// Callees: CTCTavernGame::GetDef(CDefPointer*) 0x005EA000; CTCTavernGame::GetHeroStats(CTCHeroStats**)
//          0x005EB4B0 (out parameter); CTCTavernGame::GetText(unsigned long) 0x005E9E70; CCharString::FormatDouble(long
//          digits, double) 0x009A08B0 (static `__fastcall`, hidden result in ecx, digits in edx; Ego_r.pdb names it
//          `GFFloatToCharString(double, long)`, the landed callers' spelling is kept);
//          CCharString::ToWideString() const 0x0099E480; CWideString::operator+=(const CWideString&) 0x0099B8D0;
//          CWideString(const CWideString&) 0x0099B720 (the copy-out, VC7.1 has no NRVO); ~CWideString 0x0099B510;
//          ~CCharString 0x0099EAE0; the def's slot 1 on release.
// Layout: CTavernGameDef::BestScore +0xb4 (PDB offset holds); retail CTCHeroStats::BestTimeGuessTheAddition +0x190
//         (Ego_r.pdb +0x1a8; engine/CTCHeroStats.h carries PDB offsets, so a local model; the landed vfunc_33 0x007D7BA0
//         reads the same word).
// Shape: the stats out pointer is left uninitialised (no zero store; its ShoveHaPenny twin 0x007CF5B0 zeroes it);
//        `best != 0.0f` is `fld [0.0] ; fld best ; fucompp ; test ah,44h ; jnp`; the appended number is a chain
//        of temporaries destroyed right after the `+=`; the named result string is copied out and destroyed, then the
//        null-tested CDefPointer dtor calls the def's inline ReleaseTemporary().
// Layout (supersedes any local-model note above): engine/CTCHeroStats.h now has the retail STLport 4.6 offsets, so the data
//   members come from the shared header; the class below keeps only the declarations this body needs.
#define CTCHeroStats CTCHeroStatsDonor
#include "engine/CTCHeroStats.h"
#undef CTCHeroStats
class CWideString { public:
    void* m_data;
    CWideString(const CWideString& other);      // 0x0099B720
    ~CWideString();                             // 0x0099B510
    const CWideString& operator+=(const CWideString& other);   // 0x0099B8D0
};
class CCharString { public:
    void* m_data;
    ~CCharString();                             // 0x0099EAE0
    CWideString ToWideString() const;           // 0x0099E480
};
// 0x009A08B0: Ego_r.pdb + FableWin.pdb ?GFFloatToCharString@@YI?AVCCharString@@NJ@Z (NF94, q11248; was the stand-in static CCharString::FormatDouble)
CCharString __fastcall GFFloatToCharString(double n, long precision);

struct CRefCounted {
    long m_count;
    void DecRef() { --m_count; }
    long GetRefCount() const { return m_count; }
};
struct CDefVirtual {
    virtual void v00();
    virtual void Destroy();                     // slot 1
};
class CTavernGameDef : public CDefVirtual, public CRefCounted { public:
    unsigned char _pad_0x08[0xac];
    unsigned long BestScore;                    // +0xb4
    void ReleaseTemporary()
    {
        DecRef();
        if (GetRefCount() == 0)
            Destroy();
    }
};
template <class T> class CDefPointer;
template <> class CDefPointer<const CTavernGameDef> { public:   // agentNF19: the retail class template (Ego_r ?GetDef@CTCTavernGame@@QAEXPAV?$CDefPointer@$$CBVCTavernGameDef@@@@@Z)
    CTavernGameDef* Object;
    CDefPointer() : Object(0) {}
    ~CDefPointer() { if (Object) Object->ReleaseTemporary(); }
    CTavernGameDef* operator->() const { return Object; }
};

class CTCHeroStats : public CTCHeroStatsDonor {
 public:                           // retail layout (PDB - 0x18 here)
};

class CTCTavernGame { public:
    virtual void v00();
    void GetDef(CDefPointer<const CTavernGameDef>* out);    // 0x005EA000
    void GetHeroStats(CTCHeroStats** stats);    // 0x005EB4B0
    CWideString GetText(unsigned long id);      // 0x005E9E70
};

struct CTCTavernGameSpotTheAddition : CTCTavernGame {
    virtual CWideString GetBestScore();
};

CWideString CTCTavernGameSpotTheAddition::GetBestScore()
{
    CDefPointer<const CTavernGameDef> def;
    GetDef(&def);
    CTCHeroStats* stats;
    GetHeroStats(&stats);
    CWideString text = GetText(def->BestScore);
    if (stats->BestTimeGuessTheAddition != 0.0f)
        text += GFFloatToCharString(stats->BestTimeGuessTheAddition, 1).ToWideString();
    return text;
}