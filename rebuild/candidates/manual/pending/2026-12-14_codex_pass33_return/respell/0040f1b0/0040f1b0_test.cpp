#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_CUSERPROFILEMANAGER_VIRTUAL_DTOR
#define FABLE_RETAIL_CCOUNTEDPOINTER_RESET_CAMERA_DECL
#include "engine/CUserProfileManager.h"
#include "engine/CCountedPointer.h"
#include <cstdio>
#include <cassert>

static unsigned destroyed;
CUserProfileManager::~CUserProfileManager() { ++destroyed; }

int main()
{
    typedef CCountedPointer<CUserProfileManager> Handle;
    for(unsigned i=0;i<4096;++i){
        unsigned before=destroyed;
        Handle owner;
        owner.Reset(0);
        assert(!owner.Data && !owner.Info);
        CUserProfileManager* original=new CUserProfileManager;
        owner.Reset(original);
        assert(owner.Info && owner.Info->Data==original && owner.Data==original);
        assert(owner.Info->RefCount==1 && owner.Info->DeleteFunc);
        owner.Info->DeleteFunc(0);
        assert(destroyed==before);
        if(i%2){
            Handle second(owner);
            assert(owner.Info->RefCount==2);
            owner.Reset(0);
            assert(second.Data==original && second.Info->RefCount==1 && before==destroyed);
            second.Reset(0);
        }else owner.Reset(0);
        assert(!owner.Data && !owner.Info && destroyed==before+1);
        owner.Reset(new CUserProfileManager);
        owner.Reset(new CUserProfileManager);
        assert(destroyed==before+2 && owner.Info && owner.Info->RefCount==1);
        owner.Reset(0);
        assert(destroyed==before+3);
    }
    std::printf("0040f1b0_TEST PASS 4096 reset, shared release, virtual deletion and replacement cycles\n");
    return 0;
}
