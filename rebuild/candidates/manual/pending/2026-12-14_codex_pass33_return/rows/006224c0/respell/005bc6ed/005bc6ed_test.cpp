#define FABLE_TEST_LINK_SUBJECT
#include <cassert>
#include <cstdio>
namespace NInventory {class CTCInventoryBase {public:void CaptureBackBufferToTexture();};}
class CUserProfileManager {
public:
    static CUserProfileManager& __fastcall Get();void CaptureBackBufferForUIBackground();
    unsigned times;
};
static CUserProfileManager profiles[17];
static unsigned selected,getCount;
inline CUserProfileManager& __fastcall CUserProfileManager::Get(){++getCount;return profiles[selected];}
inline void CUserProfileManager::CaptureBackBufferForUIBackground(){++times;}
int main(){
    CUserProfileManager::Get().CaptureBackBufferForUIBackground();
    profiles[0].times=0;getCount=0;
    unsigned expected[17]={0};NInventory::CTCInventoryBase sources[5];
    for(unsigned i=0;i<8192;++i){
        selected=(i*13+i/17)%17;
        sources[i%5].CaptureBackBufferToTexture();++expected[selected];
        assert(getCount==i+1);
        for(unsigned j=0;j<17;++j)assert(profiles[j].times==expected[j]);
    }
    puts("005bc6ed_TEST PASS 8192 profile selections");return 0;
}
