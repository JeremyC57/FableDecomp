#define FABLE_TEST_LINK_SUBJECT
#include <assert.h>
#include <stdio.h>
#include <string.h>
class CBaseObject;
struct ObjectBlock { CBaseObject* object; long count; };
class CBaseIntelligentPointer {
public:
    void* vtable;
    ObjectBlock* block;
    CBaseObject* GetPItem() const;
};
class CTCShop { public: bool IsShopKeeperAvailable() const; };
#ifndef FABLE_TEST_NATIVE_PANEL
inline CBaseObject* CBaseIntelligentPointer::GetPItem() const
{
    return block ? block->object : 0;
}
#endif
int main()
{
    struct Slot { long key; void* value; };
    unsigned long shop[0x60/4] = {0}, thing[0xa0/4] = {0}, keeper[0x44/4] = {0};
    Slot slots[] = {{143, 0}, {144, keeper}, {145, 0}, {146, 0}};
    ObjectBlock record = {reinterpret_cast<CBaseObject*>(thing), 1};
    CBaseIntelligentPointer* handle = reinterpret_cast<CBaseIntelligentPointer*>(&shop[0x10/4]);
    for (unsigned i = 0; i < 8192; ++i) {
        const long state = (i/32)%3;
        const bool present = (i&1) != 0, alive = (i&2) != 0, hasShop = (i&4) != 0, repressed = (i&8) != 0;
        unsigned first = (i&16) ? 1 : 0;
        shop[0xc/4] = state;
        handle->block = present ? &record : 0;
        reinterpret_cast<unsigned char*>(thing)[0x91] = alive ? 0 : 1;
        thing[0x30/4] = hasShop ? 1u<<16 : 0;
        thing[0x44/4] = reinterpret_cast<unsigned long>(&slots[first]);
        thing[0x48/4] = reinterpret_cast<unsigned long>(&slots[3]);
        thing[0x4c/4] = reinterpret_cast<unsigned long>(&slots[3]);
        reinterpret_cast<unsigned char*>(keeper)[0x42] = repressed ? 1 : 0;
        assert(handle->GetPItem() == (present ? record.object : 0));
        assert(reinterpret_cast<CTCShop*>(shop)->IsShopKeeperAvailable() ==
               (state == 0 && present && alive && hasShop && repressed));
        assert(record.count == 1);
    }
    puts("00773aa0_TEST PASS 8192 stock, pointer, component lookup and opinion cases");
    return 0;
}
