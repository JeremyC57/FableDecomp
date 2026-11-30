// CCreatureAction_TrollVulnerableOutOf::CCreatureAction_TrollVulnerableOutOf(CThingCreatureBase&) -- base CCombatActionBase(owner, 50, zeroed CSoundPair), own vtable (0x01285F44, rtti-vtables.tsv), then the animation name "VULNERABLE_OUTOF"
// Leaf: ??0CCreatureAction_TrollVulnerableOutOf@@QAE@AAVCThingCreatureBase@@@Z
// Naming (NF541, 2026-11-30): FableWin.pdb (one PDB set: used as proven, owner 2026-11-30; not in Ego_r); the owner is a reference (was a pointer, only dereferenced; R489-3). No engine
//   header declares this constructor (NF533-1). Was ??0CCreatureAction_TrollVulnerableOutOf@@QAE@PAVCThingCreatureBase@@@Z.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008E4490, length 87 bytes.
// Callees: CCombatActionBase::CCombatActionBase(CThingCreatureBase&, long, const CSoundPair&) @ 0x00858030,
// CCharString::CCharString(const char*, long) @ 0x0099EBF0 (literal "VULNERABLE_OUTOF"), CCombatActionBase::SetCombatAnimation
// @ 0x008574D0 (manifest label "CTCInGameMenu::SetPDef" is propagated; the landed combat-action shells name it so),
// CCharString::~CCharString @ 0x0099EAE0
// Shape: the sound pair is built zeroed on the stack by its inline constructor (register-zeroed stores before the
// base call), the vtable store sits between the base call and the scoped CCharString (a named local in its own
// block: a bare temporary would reuse the constructor's returned pointer, GOTCHAS), the name is destroyed before
// `this` is returned.
class CThingCreatureBase;

class CSoundPair { public:                         // two sound ids, zeroed by the inline constructor (the register-zeroed
    long FirstSound;                        //   stack stores before the base call: an embedded object's inline ctor)
    long LastSound;
    CSoundPair() : FirstSound(0), LastSound(0) { }
};

class CCharString { public:                        // retail CCharString is one pointer (fable_string.h); declared locally for the
    char* m_pData;                          //   defaulted length of the conversion constructor
    CCharString(const char* text, long length = -1);   // 0x0099EBF0
    ~CCharString();                                    // 0x0099EAE0
};

class CCombatActionBase { public:                  // retail sizeof 0x114 (the PDB build is 0x12c: three containers are 4 bytes wider there)
    virtual void v00();
    unsigned char _body[0x114 - 4];
    // NF123 (2026-11-20, q6404): creature by reference, Ego_r.pdb ??0CCombatActionBase@@QAE@AAVCThingCreatureBase@@JABVCSoundPair@@@Z (0x00858030; was PAV).
    CCombatActionBase(CThingCreatureBase& owner, long actionCode, const CSoundPair& sound);   // 0x00858030
public:
    void SetCombatAnimation(const CCharString&);   // 0x008574D0
};

class CCreatureAction_TrollVulnerableOutOf : public CCombatActionBase { public:             // vtable 0x01285F44; adds no data
    virtual void v00();
    CCreatureAction_TrollVulnerableOutOf(CThingCreatureBase& owner);
};

CCreatureAction_TrollVulnerableOutOf::CCreatureAction_TrollVulnerableOutOf(CThingCreatureBase& owner)
    : CCombatActionBase(owner, 50, CSoundPair())
{
    {
        CCharString name("VULNERABLE_OUTOF");         // conversion-constructor length default (-1), re-addressed with lea
        SetCombatAnimation(name);            // 0x008574D0
    }
}