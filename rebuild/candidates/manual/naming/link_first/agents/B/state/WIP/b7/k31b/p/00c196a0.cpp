// CObjectMap::Find(const LHA::CET& key) -- resolves a lookup key: picks the scope (the key's own scope record, else the map owner's default at +4 +0x3c), then looks the object up by name when the key carries one, else by its value through the scope's id finder (type 0) or the scope's second finder (type 1); 0 for any other type
// Leaf: ?Find@CObjectMap@@QAEPAVCNamedEntry@@ABVCET@LHA@@@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C196A0, 186 bytes (+ int3 padding), __fastcall `ret 4`, EH-framed.
// Identity: the libpk map lookup the landed Resolve rows 0x00C19AD0 / 0x00C19B70 / 0x00C19C10 call as their Find
//   (also 0x00C11B00, 0x00C1340C, 0x00C199D7). Callees: GetScope @ 0x00C19680 (same TU: `key ? key + 0xc : m_4 +
//   0x3c`), the name finder @ 0x00C101D0 (const string&, 0), the two id finders @ 0x00C10140 / 0x00C10120 (each
//   forwards the id by address to a virtual slot 17), the MFC-style string @ 0x00C0BFE0 / 0x00C0BA40.
// Shape: ONE result variable initialised to 0 (retail zeroes eax before the name test, so the name lands in ecx);
//   per-path `return`s instead give a fourth epilogue with its own `xor eax,eax` (grade 1). The implicit string
//   temporary is built in the dead key slot (EH state 0 only around the name finder); the type `switch` tests case 0
//   first and lays it out last, sharing the final epilogue with the default; GetScope's body sits above (the retail TU
//   holds it right before this function).
// Label correction: the catalog's `TemplateConstruct_AndFindAnimation` is propagated; descriptive names.
// Name (strong-copy rows, 2026-12-22): descriptive (libpk has no PDB); the class is the landed home 0x00C19680's CObjectMap, without this row's old address suffix.
// Key: LHA::CET (engine/LHA_CET.h, both PDBs). The offsets read here are NumType +4, NumId +8, TextId +0xc and Bank +0x10; FindEvent 0x00C11AC0 passes its CET on.
// TU: Option S. This file also holds GetScope 0x00C19680, whose row includes it. Likely one source file, not proven: the two are adjacent, and with GetScope only declared this
//   function is 190 v 186 bytes.
class CString { public:                  // MFC-style string: one word
    char* m_pchData;
    CString(const char* text);    // 0x00C0BFE0
    ~CString();                   // 0x00C0BA40
};

struct CItem;                             // the keyed item
class CNamedEntry;
struct CItemDispatcher {                  // the landed spelling of the set's id finder
    CItem* FindItem(long id);                              // 0x00C10140
};
class CNamedSet { public:                 // the named set in a scope record
    CItem* Find(const CString& name, long* index);         // 0x00C101D0
    CNamedEntry* FindByHash(unsigned long hash);           // 0x00C10120
};
struct SScopeRecord {                     // the part of the bank read here
    unsigned char _pad[0xc];
    unsigned char m_set[4];                // +0x0c
};
struct CObjectMapOwner {
    unsigned char _pad[0x3c];
    unsigned char m_defaultSet[4];         // +0x3c
};
#include "engine/LHA_CET.h"                // the key
#include "libpk/CObjectMap.h"             // the map itself, 0x00C196A0

#pragma auto_inline(off)
CNamedSet* CObjectMap::GetScope(LHA::CBank* bank)       // 0x00C19680
{
    CNamedSet* scope = (CNamedSet*)m_pOwner->m_defaultSet;
    if (bank)
        scope = (CNamedSet*)reinterpret_cast<SScopeRecord*>(bank)->m_set;
    return scope;
}
#pragma auto_inline(on)

CNamedEntry* CObjectMap::Find(const LHA::CET& key)        // 0x00C196A0
{
    CNamedSet* scope = GetScope(key.Bank);
    CNamedEntry* result = 0;
    if (key.TextId) {
        result = reinterpret_cast<CNamedEntry*>(scope->Find(key.TextId, 0));
    } else {
        switch (key.NumType) {
        case LHA::CET::E_TYPE_NUM_ID:
            result = reinterpret_cast<CNamedEntry*>(reinterpret_cast<CItemDispatcher*>(scope)->FindItem(key.NumId));
            break;
        case LHA::CET::E_TYPE_HASHED_TEXT:
            result = scope->FindByHash(key.NumId);
            break;
        }
    }
    return result;
}
