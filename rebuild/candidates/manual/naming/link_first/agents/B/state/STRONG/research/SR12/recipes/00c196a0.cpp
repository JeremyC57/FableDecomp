// Leaf: ?Find@CObjectMap@@QAEPAUCNamedEntry@@PBUSObjectKey@@@Z
// Flags: /EHsc
class CString { public:                  // MFC-style string: one word
    char* m_pchData;
    CString(const char* text);    // 0x00C0BFE0
    ~CString();                   // 0x00C0BA40
};

struct CItem;                             // the keyed item (libpk/CItem.h)
struct CNamedEntry;
class CNamedSet { public:                 // the named set in a scope record
    CNamedEntry* Find(const CString& name, long* index);   // 0x00C101D0
    CNamedEntry* FindById(long id);                        // 0x00C10140
    CNamedEntry* FindByHash(unsigned long hash);           // 0x00C10120
};
struct SScopeRecord {
    unsigned char _pad[0xc];
    unsigned char m_set[4];                // +0x0c
};
struct SObjectKey {
    long m_0;
    long m_type;                           // +0x04: 0 id, 1 name hash
    long m_value;                          // +0x08
    const char* m_pName;                   // +0x0c
    SScopeRecord* m_pScope;                // +0x10
};
struct CObjectMapOwner {
    unsigned char _pad[0x3c];
    unsigned char m_defaultSet[4];         // +0x3c
};
class CObjectMap { public:
    long m_0;
    CObjectMapOwner* m_pOwner;             // +0x04
    CNamedSet* GetScope(SScopeRecord* record);
    CNamedEntry* Find(const SObjectKey* key);
};

#pragma auto_inline(off)
CNamedSet* CObjectMap::GetScope(SScopeRecord* record)       // 0x00C19680
{
    CNamedSet* scope = (CNamedSet*)m_pOwner->m_defaultSet;
    if (record)
        scope = (CNamedSet*)record->m_set;
    return scope;
}
#pragma auto_inline(on)

CNamedEntry* CObjectMap::Find(const SObjectKey* key)        // 0x00C196A0
{
    CNamedSet* scope = GetScope(key->m_pScope);
    CNamedEntry* result = 0;
    if (key->m_pName) {
        result = scope->Find(key->m_pName, 0);
    } else {
        switch (key->m_type) {
        case 0:
            result = scope->FindById(key->m_value);
            break;
        case 1:
            result = scope->FindByHash(key->m_value);
            break;
        }
    }
    return result;
}
