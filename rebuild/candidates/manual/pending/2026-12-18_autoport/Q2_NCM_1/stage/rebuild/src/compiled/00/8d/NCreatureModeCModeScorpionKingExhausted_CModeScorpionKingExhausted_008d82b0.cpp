// NCreatureMode::CModeScorpionKingExhausted::CModeScorpionKingExhausted(CThing&) -- creature-mode ctor: filter at +0x6c, owner at +0x78
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008D82B0.
// Leaf: ??0CModeScorpionKingExhausted@NCreatureMode@@QAE@AAVCThing@@@Z
// Naming (PLAN7 Q2, 2026-12-18): the self is now the PDB reference form ??0CModeScorpionKingExhausted@NCreatureMode@@QAE@AAVCThing@@@Z (Ego_r + FableWin;
//   was the pointer form ...@@QAE@PAVCThing@@@Z, which the Alloc 0x0073A290 now also leaves). Signature only: the bytes are the same.
// Label correction: the catalog row says CModeCreatureIsProjectile, but the vtable store 0x012858A0 is NCreatureMode::CModeScorpionKingExhausted (rtti-vtables.tsv).
// Shared shape (same family as the landed CModeBerserk ctor @ 0x007409C0): the base constructor
// @ 0x00861E00 runs with the owner, the class vtable (0x012858A0) is installed, then the
// CAnimFilterOfGroup member at +0x6c (vtable 0x01267568) is built from an implicit CCharString
// conversion temporary of the literal @ 0x012858D0: its inline ctor default-constructs the string
// (0x0099E4B0), assigns the name (0x0099EFB0) and stores the CRC (0x004014A0, __fastcall
// seed/data/length; the empty literal 0x0129AAF4 when the string has no block). The temporary dies
// (0x0099EAE0) before the remaining initialisers run.
class CThing;

class CCharStringData { public:
    const char* m_pData;                   // +0
    unsigned long m_length;                // +4
};

class CCharString { public:
    CCharStringData* m_pData;
    CCharString();                         // 0x0099E4B0
    CCharString(const char* text, long length = -1);   // 0x0099EBF0
    ~CCharString();                        // 0x0099EAE0
    const CCharString& operator=(const CCharString& other);   // 0x0099EFB0
};

class CCRC {
public:
    static unsigned long __fastcall Calc(unsigned long, const void*, unsigned long);   // 0x004014A0
};   // 0x004014A0: CRC

class CAnimFilterOfGroup { public:
    virtual void v00();
    CCharString m_string;                  // +4
    unsigned long m_hash;                  // +8
    CAnimFilterOfGroup(const CCharString& name)
        : m_string()
    {
        m_string = name;
        const char* data;
        unsigned long length;
        if (name.m_pData == 0) {
            length = 0;
            data = "";
        }
        else {
            length = name.m_pData->m_length;
            data = name.m_pData->m_pData;
        }
        m_hash = CCRC::Calc(0, data, length);
    }
};

struct CModeBase_00861e00 {
    virtual void v00();
    unsigned char _body[0x64];
    CModeBase_00861e00(CThing* thing);     // 0x00861E00
};

namespace NCreatureMode {

struct CModeScorpionKingExhausted : CModeBase_00861e00 {
    unsigned long RecoveryCount;             // +0x68 (not touched by the ctor)
    CAnimFilterOfGroup m_animFilter;       // +0x6c
    CThing* m_pOwner;                      // +0x78
    virtual void v00();
    CModeScorpionKingExhausted(CThing& thing);
};

CModeScorpionKingExhausted::CModeScorpionKingExhausted(CThing& thing)
    : CModeBase_00861e00(&thing)
    , m_animFilter("EXHAUSTED")            // literal @ 0x012858D0 (masked)
    , m_pOwner(&thing)
{
}

}