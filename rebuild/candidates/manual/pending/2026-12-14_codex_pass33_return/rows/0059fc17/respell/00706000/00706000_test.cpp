#include <cstdio>
#include <cassert>
#include <cstring>
enum EHeroAttachableAppearanceModifierType { HAIR, HORN, CLOTHING };
struct Modifier { long index; bool rendered; char spare[3]; };
template<class T> struct Range { T* first; T* last; T* limit; };
class CTCHeroAttachableAppearanceModifiers {
public:
    unsigned char prefix[0x30];
    Range<Range<Modifier> > slots;
    unsigned char tail[12];
    bool IsWearingAppearanceModifier(long,EHeroAttachableAppearanceModifierType) const;
};
static unsigned seed=766373u;
static unsigned rnd() { seed=seed*1664525u+1013904223u; return seed>>8; }
int main() {
    CTCHeroAttachableAppearanceModifiers hero,copy;
    memset(&hero,0x94,sizeof hero);
    Range<Modifier> categories[3],previous[3];
    Modifier items[3][10],before[3][10];
    hero.slots.first=categories;hero.slots.last=hero.slots.limit=categories+3;
    unsigned hits[3]={0},miss[3]={0};
    for(unsigned i=0;i<16384;++i) {
        memset(items,0xb3,sizeof items);
        int type=rnd()%3;
        long target=long(rnd()%9)-4;
        bool expected=false;
        for(int c=0;c<3;++c) {
            unsigned lead=rnd()%3,count=rnd()%8;
            categories[c].first=items[c]+lead;categories[c].last=items[c]+lead+count;categories[c].limit=items[c]+10;
            for(unsigned k=0;k<10;++k) {
                items[c][k].index=long(rnd()%9)-4;items[c][k].rendered=(rnd()%2)!=0;
                if(c==type && lead<=k && k<lead+count && items[c][k].index==target)expected=true;
            }
        }
        if(i%8==0) {categories[type].first=categories[type].last=categories[type].limit=0;expected=false;}
        copy=hero;memcpy(previous,categories,sizeof categories);memcpy(before,items,sizeof items);
        bool got=hero.IsWearingAppearanceModifier(target,EHeroAttachableAppearanceModifierType(type));
        assert(got==expected);++(got?hits[type]:miss[type]);
        assert(memcmp(&hero,&copy,sizeof hero)==0 && memcmp(previous,categories,sizeof categories)==0 && memcmp(before,items,sizeof items)==0);
    }
    for(unsigned k=0;k<3;++k)assert(hits[k] && miss[k]);
    puts("00706000_TEST PASS 16384 indexed appearance searches");
}
