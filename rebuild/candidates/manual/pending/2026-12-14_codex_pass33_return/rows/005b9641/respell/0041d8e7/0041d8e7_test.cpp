#define FABLE_TEST_LINK_SUBJECT
#include <cassert>
#include <cstdio>
#include <cstring>

// These narrow fixture views cover the object fields used by the real method.
class CDefClassBase {
public:
    void* table;
    unsigned long count;
};
template<class T> class CDefPointer {
public:
    CDefClassBase* object;
    explicit CDefPointer(CDefClassBase* p=0) : object(p) { if (object) ++object->count; }
    CDefPointer(const CDefPointer& p) : object(p.object) { if (object) ++object->count; }
    ~CDefPointer() { if (object) { assert(object->count > 1); --object->count; } }
};
static int keys, destroyed, queries, fetches, globals;
class CCharString {
public:
    const char* data;
    inline CCharString(const char* text, long length) : data(text) {
        assert(!std::strcmp(text, "UI_MISC_THINGS_DEF") && length == -1);
        ++keys;
    }
    inline ~CCharString() { ++destroyed; }
};
class CDefinitionManager {
public:
    long index;
    CDefClassBase* value;
    long GetGlobalIndexFromClassIndex(const CCharString&, long) const;
    CDefPointer<const CDefClassBase> GetPDefFromGlobalIndex(long) const;
};
class CGameDefinitionManager : public CDefinitionManager {
public:
    static CGameDefinitionManager& __fastcall Get();
};
static CGameDefinitionManager fallback;
static CDefinitionManager* expected;
inline CGameDefinitionManager& __fastcall CGameDefinitionManager::Get() {
    assert(expected == &fallback);
    ++globals;
    return fallback;
}
inline long CDefinitionManager::GetGlobalIndexFromClassIndex(const CCharString& key, long index) const {
    assert(this == expected && index == 1 && !std::strcmp(key.data, "UI_MISC_THINGS_DEF"));
    assert(keys == 1 && destroyed == 0);
    ++queries;
    return this->index;
}
inline CDefPointer<const CDefClassBase> CDefinitionManager::GetPDefFromGlobalIndex(long index) const {
    assert(this == expected && index > 0 && index == this->index && destroyed == 1);
    ++fetches;
    return CDefPointer<const CDefClassBase>(value);
}
namespace NUISystem {
class CUIMiscThingsDef;
class CManager {
public:
    unsigned char prefix[0x64-4];
    CDefinitionManager* supplied;
    virtual CDefPointer<CUIMiscThingsDef> GetMiscThingsDef();
};
}
int main() {
    CDefinitionManager local;
    CDefClassBase object;
    NUISystem::CManager manager;
    object.table = 0;
    expected = &fallback;
    object.count = 1;
    fallback.index = 3;
    fallback.value = &object;
    {
        CCharString name("UI_MISC_THINGS_DEF", -1);
        assert(CGameDefinitionManager::Get().GetGlobalIndexFromClassIndex(name, 1) == 3);
    }
    {
        CDefPointer<const CDefClassBase> handle = fallback.GetPDefFromGlobalIndex(3);
        assert(handle.object == &object && object.count == 2);
    }
    assert(object.count == 1);
    for (unsigned i=0; i<8192; ++i) {
        manager.supplied = (i & 1) ? &local : 0;
        expected = manager.supplied ? manager.supplied : &fallback;
        expected->index = long((i / 2) % 17) - 2;
        expected->value = ((i / 34) & 1) ? &object : 0;
        const unsigned long before = object.count = 1 + (i % 31);
        globals = keys = destroyed = queries = fetches = 0;
        {
            CDefPointer<NUISystem::CUIMiscThingsDef> result = manager.GetMiscThingsDef();
            CDefClassBase* want = expected->index > 0 ? expected->value : 0;
            assert(result.object == want && object.count == before + (want != 0));
            assert(globals == (manager.supplied ? 0 : 2));
            assert(queries == 1 && fetches == (expected->index > 0));
            assert(keys == 1 && destroyed == 1);
        }
        assert(object.count == before);
    }
    std::puts("0041d8e7_TEST PASS 8192 supplied and fallback UI definition lookups");
}
