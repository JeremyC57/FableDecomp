// CCombatAction_FallStunned::CCombatAction_FallStunned(CThingCreatureBase&, CThingCreatureBase*, const CCharString&) -- fall-stunned combat action: base (owner, the thing or else the owner, action code 250, empty sound pair), then the animation name, defaulting when empty
// Leaf: ??0CCombatAction_FallStunned@@QAE@AAVCThingCreatureBase@@PAV1@ABVCCharString@@@Z
// Naming (NF541, 2026-11-30): Ego_r.pdb / FableWin.pdb; the owner is a reference and the other creature a CThingCreatureBase pointer (it is
//   null-tested: stays a pointer). No engine header declares the class (NF533-1). Was
//   ??0CCombatAction_FallStunned@@QAE@PAVCThingCreatureBase@@PAVCThing@@ABVCCharString@@@Z.
// Retail: Fable.exe (TLC, VC7.1) @ 0x008EDA90, 176 bytes incl. padding (`ret 0Ch`). Own vtable 0x012880E4.
// Callees: CCombatActionBase::CCombatActionBase(CThingCreatureBase*, CThing*, long, const CSoundPair&) @ 0x00857F30,
//          CCombatActionBase::SetCombatAnimation(const CCharString&) @ 0x008574D0 (manifest "CTCInGameMenu::SetPDef" is propagated),
//          CBasicString<char>::operator==(const char*) @ 0x004115A0, CCharString(const char*, long) @ 0x0099EBF0 / dtor @ 0x0099EAE0.
// Data: "" @ 0x0122D70E, the default animation name @ 0x0127717C.
// Shape: the thing defaults to the owner (`thing ? thing : owner`); the empty test is the natural `if (animName == "")`
//          with the inline CCharString::operator==(const char*) whose null-block arm is `if (strcmp(text, "") == 0)
//          return true; return false;` (VC7.1 branches off the 1-byte repe cmpsb flags); the default name is a named local
//          (its address is re-taken for the SetAnimName push, as retail).
#include <string.h>
// CCharString model (Ego_r.pdb layout, byte-exact with retail, as the landed CCharString::operator!= 0x0099E960): a 4-byte
// handle on a 17-byte shared block {CBasicString<char> PData/StringLength/DataLength:31/UseFastExtend:1, NoRefs +0xd}.
#pragma pack(push, 1)
template <class T> class CBasicString { public:                       // CBasicString<char>, 13 bytes
    char*         PData;                        // +0x00
    unsigned long StringLength;                 // +0x04
    unsigned long DataLength : 31;              // +0x08
    bool          UseFastExtend : 1;            // +0x0c
    bool operator==(const char* text) const;    // 0x004115A0
};
class CCharStringData { public:                        // 17 bytes
    CBasicString<char> Data;                      // +0x00
    long             NoRefs;                    // +0x0d
};
#pragma pack(pop)
class CCharString {
public:
    CCharStringData* PStringData;               // +0x00
    CCharString(const char* text, long length); // 0x0099EBF0
    ~CCharString();                             // 0x0099EAE0
    bool operator==(const char* text) const
    {
        if (PStringData == 0) {
            if (strcmp(text, "") == 0)
                return true;
            return false;
        }
        return PStringData->Data == text;
    }
    bool operator!=(const char* text) const { return !(*this == text); }
};

class CThing { public: };
class CThingCreatureBase : public CThing { public: };
class CSoundPair { public:
    long FirstSound;
    long LastSound;
    CSoundPair() : FirstSound(0), LastSound(0) { }
};
class CCombatActionBase { public:                  // retail sizeof 0x114
    virtual void v00();
    unsigned char _body[0x114 - 4];
    CCombatActionBase(CThingCreatureBase& owner, CThing& target, long actionCode, const CSoundPair& sound);   // 0x00857F30
public:
    void SetCombatAnimation(const CCharString&);   // 0x008574D0
};
// Literal (NF420, 2026-11-25): made-up data symbol(s) replaced by retail's pooled literal (/GF-merged ??_C@) at each use site:
//   g_DefaultFallStunnedAnim (table ?g_DefaultFallStunnedAnim@@3QBDB -> 0x0127717C) -> "RESPONSE_GENERIC_HIT_BACK_KNOCKDOWN"

class CCombatAction_FallStunned : public CCombatActionBase { public:   // vtable 0x012880E4
    virtual void v00();
    CCombatAction_FallStunned(CThingCreatureBase& owner, CThingCreatureBase* thing, const CCharString& animName);
};

CCombatAction_FallStunned::CCombatAction_FallStunned(CThingCreatureBase& owner, CThingCreatureBase* thing, const CCharString& animName)
    : CCombatActionBase(owner, *(thing ? thing : &owner), 250, CSoundPair())
{
    if (animName == "") {
        CCharString name("RESPONSE_GENERIC_HIT_BACK_KNOCKDOWN", -1);
        SetCombatAnimation(name);
    } else
        SetCombatAnimation(animName);
}