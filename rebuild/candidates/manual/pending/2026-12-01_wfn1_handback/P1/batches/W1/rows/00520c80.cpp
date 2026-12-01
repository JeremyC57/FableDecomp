// CThingManager::OnThingKill(CThing* thing) -- when a persistence-tracked thing dies, records it (UID, persistence kind and a CRC of its section name) in the entity runtime persistence
// Grade: RELOCATION_MATCH -- the section name is bound to a `const CCharString& name` local and both inline accessors run on it, so VC7.1 keeps the string-data pointer from the length test in eax and re-tests it for the text (`test eax,eax ; jne ; mov eax,offset empty ; jmp ; mov eax,[eax]`); the text accessor is the landed `PStringData == 0 ? "" : ...` ternary
// Leaf: ?OnThingKill@CThingManager@@QAEXAAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00520C80, length 111 bytes (`ret 4`, + int3 padding).
// Callees: CThing::IsGameStatePersisted @ 0x004C8280, CThing::IsLevelPersistent @ 0x004C82A0, CRC Calc(ulong seed, const void* data,
// ulong length) @ 0x004014A0 (__fastcall), CEntityRuntimePersistence::AddPersistedDeadEntity(unsigned __int64 uid, bool gameState,
// ulong sectionCRC) @ 0x00520330.
// Globals: the CCharString empty text @ 0x0129AAF4.
// Layout (retail, local model): CThing UID (64-bit) +0x18, SectionName (CCharString) +0x58, flag byte +0x93 (bit 1 = persistence
// tracked); CThingManager EntityRuntimePersistence at retail +0xa0 (PDB +0xbc).
// Shape: named locals in retail load order: the section-name length and text (inline CCharString GetLength() / GetString()),
// then the UID, then the CRC call; the second IsGameStatePersisted call is the bool argument.
// Naming (NF491 sr491): self ?OnThingKill@CThingManager@@QAEXPAVCThing@@@Z -> ?OnThingKill@CThingManager@@QAEXAAVCThing@@@Z (ptr2ref p0; SELF_EDIT_CLASSES signature_unique: the one PDB overload)
// wfn1 WN1A (2026-12-01): the callee 0x00520330 is Ego_r.pdb ?AddPersistedDeadEntity@CEntityRuntimePersistence@NThingManager@@QAEX_K_NK@Z
//   (engine/NThingManager_CEntityRuntimePersistence.h, the FABLE_RETAIL_CENTITYRUNTIMEPERSISTENCE_LOADSCRIPT declarations), was the global-scope stand-in struct CEntityRuntimePersistence; CCharString / CCRC
//   now come from that header's fable_string.h / engine/CCRC.h (the local models are gone: the inline GetLength / GetAsCharArray are the
//   same `PStringData == 0` tests, and the empty text 0x0129AAF4 is Ego_d ?NullChar@CCharString@@1DB (one PDB set), was the literal "").
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CENTITYRUNTIMEPERSISTENCE_LOADSCRIPT
#include "engine/NThingManager_CEntityRuntimePersistence.h"
#include "engine/CCRC.h"                                    // CCRC::Calc 0x004014A0 (declaration)
class CThing {
public:
    unsigned char    _pad00[0x18];
    unsigned __int64 UID;                       // +0x18
    unsigned char    _pad20[0x58 - 0x20];
    CCharString      SectionName;               // +0x58
    unsigned char    _pad5c[0x93 - 0x5c];
    unsigned char    m_flags93;                 // +0x93
    bool IsGameStatePersisted() const;          // 0x004C8280
    bool IsLevelPersistent() const;             // 0x004C82A0
};
class CThingManager { public:
    unsigned char             _pad00[0xa0];
    NThingManager::CEntityRuntimePersistence EntityRuntimePersistence;   // +0xa0
    void OnThingKill(CThing& thing);
};

void CThingManager::OnThingKill(CThing& thing)
{
    if (thing.m_flags93 & 2) {
        if (thing.IsGameStatePersisted() || thing.IsLevelPersistent()) {
            const CCharString& name = thing.SectionName;
            unsigned long length = name.GetLength();
            const char* text = name.GetAsCharArray();
            unsigned __int64 uid = thing.UID;
            unsigned long crc = CCRC::Calc(0, text, length);
            EntityRuntimePersistence.AddPersistedDeadEntity(uid, thing.IsGameStatePersisted(), crc);
        }
    }
}