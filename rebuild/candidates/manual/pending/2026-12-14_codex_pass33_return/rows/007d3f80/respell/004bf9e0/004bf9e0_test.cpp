#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <stdlib.h>
class CThing {public:void AddToRenderList();};
namespace NGraphicAppearance {
class CTCGraphicAppearance {
public:
    unsigned long words[23];
    void SetAsChanged(unsigned long);
    void exerciseClear(){ClearAllPrimitives();}
protected:
    void ClearAllPrimitives();
};
}
using NGraphicAppearance::CTCGraphicAppearance;
static CThing thing;
static CTCGraphicAppearance appearance;
static unsigned queued,cleared;
static unsigned char clearReplacement;
inline void CThing::AddToRenderList(){if(this!=&thing)abort();++queued;}
inline void CTCGraphicAppearance::ClearAllPrimitives(){
    if(this!=&appearance)abort();++cleared;
    reinterpret_cast<unsigned char*>(this)[0x58]=clearReplacement;
}
int main(){
    thing.AddToRenderList();appearance.exerciseClear();
    appearance.words[1]=reinterpret_cast<unsigned long>(&thing);
    unsigned long head[2]={0,0};appearance.words[0x38/4]=reinterpret_cast<unsigned long>(head);
    unsigned observed=0;
    for(unsigned i=0;i<32768;++i){
        const unsigned char before=static_cast<unsigned char>((i>>4)^(i>>11));
        const unsigned long reasons=(i&255)|((i&256)?0x80000100UL:0UL);
        head[0]=reinterpret_cast<unsigned long>(head+((i>>9)&1));
        clearReplacement=static_cast<unsigned char>((i>>6)^0x5a);
        const bool clear=(reasons&8) && !(before&8) && ((i>>9)&1);
        reinterpret_cast<unsigned char*>(&appearance)[0x58]=before;queued=cleared=0;
        appearance.SetAsChanged(reasons);
        if(queued!=1 || cleared!=static_cast<unsigned>(clear))return 1;
        if(reinterpret_cast<unsigned char*>(&appearance)[0x58]!=static_cast<unsigned char>((clear?clearReplacement:before)|reasons))return 2;
        observed+=cleared;
    }
    printf("004bf9e0_TEST PASS 32768 changes, %u primitive clears\n",observed);return 0;
}
