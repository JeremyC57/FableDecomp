#define FABLE_TEST_LINK_SUBJECT
#include <assert.h>
#include <stdio.h>
namespace NPlayerGui {
class CDrawQuestInfo {
public:
    class CQuestInfoElement {
    public:
        virtual bool Update();
    };
};
}
int main(){
    typedef NPlayerGui::CDrawQuestInfo::CQuestInfoElement Element;
    unsigned storage[7]={0};
    Element* e=(Element*)storage;
    for(unsigned i=0;i<8192;++i) {
        storage[1]=i;
        assert(e->Element::Update() && storage[1]==i);
    }
    puts("006567b8_TEST PASS 8192");
    return 0;
}
