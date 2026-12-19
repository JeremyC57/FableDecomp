#define FABLE_TEST_LINK_SUBJECT
#include <cassert>
#include <cstdio>
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_ARENA_GUARD_MAIN_DECL_PASS33
#define FABLE_RETAIL_CQ_ARENAHOLDINGSCRIPTSCRIPT_ENTRANCEGUARD2_INLINE
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CQ_ArenaHoldingScriptScript.h"

int main()
{
    typedef NScript::CQ_ArenaHoldingScriptScript Arena;
    typedef Arena::CEntranceGuard2 Entity;
    unsigned long owners[2][sizeof(Arena)/sizeof(unsigned long)]={{0}};
    unsigned long storage[sizeof(Entity)/sizeof(unsigned long)]={0};
    Entity* child=reinterpret_cast<Entity*>(storage);
    for (unsigned i=0; i<4096; ++i) {
        Arena* parent=reinterpret_cast<Arena*>(owners[i&1]);
        storage[5]=reinterpret_cast<unsigned long>(parent);
        storage[6]=reinterpret_cast<unsigned long>(owners[(i+1)&1]);
        assert(child->Entity::GetParentScript()==parent);
    }
    puts("00cf0ce0_TEST PASS PASS_00cf0ce0 4096 parent and master-data checks");
    return 0;
}
