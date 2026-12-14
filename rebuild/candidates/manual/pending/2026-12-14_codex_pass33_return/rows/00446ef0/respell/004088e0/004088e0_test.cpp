#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <string.h>

class CActionInputControl { public: unsigned fields[5]; };
namespace std {template<class T>class allocator;template<class T,class A=allocator<T> >class vector {public:T* first;T* last;T* end;};}
class CUserProfileManager {public: unsigned char prefix[0x54];std::vector<CActionInputControl> inputs;void ResetAssignedInputs();const std::vector<CActionInputControl>& GetAssignedInputsPassive();};
static CActionInputControl entries[24];static unsigned resets,beginAt,sizeAfter;static CUserProfileManager manager;
inline void CUserProfileManager::ResetAssignedInputs(){++resets;if(this!=&manager)resets+=10000;inputs.first=entries+beginAt;inputs.last=inputs.first+sizeAfter;inputs.end=entries+24;}
int main(){
    unsigned cases=0;manager.ResetAssignedInputs();
    for(beginAt=0;beginAt<8;++beginAt)for(sizeAfter=0;sizeAfter<12;++sizeAfter)for(unsigned n=0;n<=12;++n)for(unsigned repeat=0;repeat<8;++repeat){
        manager.inputs.first=entries+beginAt;manager.inputs.last=manager.inputs.first+n;manager.inputs.end=entries+24;
        resets=0;const std::vector<CActionInputControl>& result=manager.GetAssignedInputsPassive();
        if(&result!=&manager.inputs || resets!=(n==0) || result.first!=entries+beginAt || result.last!=result.first+(n?n:sizeAfter))return 1;
        ++cases;
    }
    printf("004088e0_TEST PASS %u passive-input cache lookups\n",cases);return 0;
}
