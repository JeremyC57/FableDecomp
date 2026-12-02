// CAIStateGroup_StealthSeekEnemy::Cleanup() -- reset the creature's interface-0x45 state (mode 8, full weight, 0xFF),
// Leaf: ?Cleanup@CAIStateGroup_StealthSeekEnemy@@EAEXXZ
// Name fix (NF96 part 2, q11460): the call to 0x00747B80 went through a made-up stand-in class CTCSeekTarget::RemoveSeeker(CThing*, long);
//   0x00747B80 is Ego_r.pdb + FableWin.pdb ?SetAsInDanger@CTCStealth@@QAEXABVCThing@@W4EDangerStatus@NStealth@@@Z (status 0 =
//   DANGER_STATUS_NULL, Ego_d LF_ENUM), declared by engine/CTCStealth.h, which the row now includes for that class.
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: re-padded by-value maps +8.
// and if the enemy is still alive with interface 0x36, tell that component the creature stopped seeking it.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0093C420, length 180 bytes (+ int3 padding).
// Callees: CVectorMap::LowerBound @ 0x0040F020 (two inlined lookups: type 0x45, bit 5 of the dword at +0x28; type 0x36,
// bit 22 of +0x24), the 0x45 component's CTCEmoteIcon::SetEmoteIcon @ 0x0071AAB0 (EMOTE_PRIORITY_NONE, 0, 0.0f, 1.0f, 0xFF), CBaseIntelligentPointer::GetPItem
// @ 0x00A01B50 (IS_THING_ALIVE, then the thing), the 0x36 component's CTCStealth::SetAsInDanger @ 0x00747B80.
// Shape: both lookups are the out-parameter GetInterface whose entry pick is one end/hit ternary (the 0x45 component
// lands in eax, `mov ecx,eax` after the pushes; the 0x36 component loads straight into ecx between the two brain
// loads); IS_THING_ALIVE inlined. The engine header flattens the base, so the class is modelled locally; PEnemy is +0x14.
// ---- shared AI state-group model (same shapes as the landed CAIStateGroup_* sources) ----
class CTCBase;
class CThing;
class CWorld;

// A thing's component table: the presence bitset at +0x20 (tested inline, bit N of dword N/32) and the sorted
// {type, component} vector map at +0x44 searched with CVectorMap::LowerBound @ 0x004365B0.
#define FABLE_RETAIL_CTCBASE                     // the CTCBase layout engine/CTCStealth.h needs (sizeof CTCStealth 76)
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#include "engine/CThing.h"
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;

class CAIBrain { public:
    unsigned char _pad[0x18];
    CThing* PCreature;                          // +0x18
};

class CAIStateGroupBase { public:
    virtual ~CAIStateGroupBase();               // slot 0
    virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual bool IsStillValid();                // slot 5  (+0x14)
    virtual void v06(); virtual void v07(); virtual void v08();
    virtual void Cleanup();                     // slot 9  (+0x24)
    virtual void OnReplace();                   // slot 10 (+0x28)
    virtual bool IsRunnable();                  // slot 11 (+0x2c)
    virtual void Update();                      // slot 12 (+0x30)
    virtual void InitStateGroup();              // slot 13 (+0x34)
    CAIBrain* PBrain;                           // +0x04
    long ScriptAIPriority;                      // +0x08
    void* Name_PStringData;                     // +0x0c
    unsigned char Terminated;                   // +0x10
    unsigned char Priority;                     // +0x11
    unsigned char Enabled;                      // +0x12
    unsigned char _pad_0x13;
};

class CBaseObject;
class CBaseObjectPointer;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#include "engine/CIntelligentPointer.h"

// `PThing = thing` is the converting-temporary + inline `SetPItem(other.GetPItem())` assignment.


inline bool IS_THING_ALIVE(const CIntelligentPointer<CThing>& p)
{
    if (p.Get() != 0) {
        if (!p.Get()->IsDead())
            return true;
    }
    return false;
}

#define FABLE_RETAIL_NSTEALTH_EDANGERSTATUS
#include "engine/CTCStealth.h"                   // the interface-0x36 component: CTCStealth::SetAsInDanger 0x00747B80
// wfr3 C21 (2026-12-02): the interface-0x45 component is CTCEmoteIcon (TCI_EMOTEICON), included after engine/CTCStealth.h
//   so its contract defaults do not reach that header; the row-local CTCStealthState::SetState
//   stand-in replaced by engine/CTCEmoteIcon.h's Ego_r.pdb / FableWin.pdb
//   ?SetEmoteIcon@CTCEmoteIcon@@QAEXW4EEmotePriority@1@JMME@Z (0x0071AAB0): priority 8 = EMOTE_PRIORITY_NONE, icon 0, 0.0f, 1.0f, 0xFF.
#define FABLE_RETAIL_EXPRESSION_INIT_PASS29
#include "engine/CTCEmoteIcon.h"

struct CAIStateGroup_StealthSeekEnemy : CAIStateGroupBase {
    CIntelligentPointer<CThing> PEnemy;            // +0x14
    private:
    virtual void Cleanup();
    public:
};

void CAIStateGroup_StealthSeekEnemy::Cleanup()
{
    CTCEmoteIcon* emote;
    if (PBrain->PCreature->GetTC(TCI_EMOTEICON, &emote))
        emote->SetEmoteIcon(CTCEmoteIcon::EMOTE_PRIORITY_NONE, 0, 0.0f, 1.0f, 0xff);
    if (IS_THING_ALIVE(PEnemy)) {
        CThing* enemy = PEnemy.Get();
        CTCStealth* stealth;
        if (enemy->GetTC(TCI_STEALTH, &stealth))
            stealth->SetAsInDanger(*PBrain->PCreature, NStealth::DANGER_STATUS_NULL);
    }
}