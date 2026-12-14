#define FABLE_TEST_LINK_SUBJECT
#include <cassert>
#include <cstdio>

class CPlayerGui { public: unsigned long words[0x380/4]; };
static CPlayerGui gui;
static unsigned long drawers[4][0x180/4];
template<class T> class CCountedPointer {public:T* item; void* info;};
template<class T> class CTBaseSingletonNoDefaultAlloc {
    static CCountedPointer<T> PClass;
};
template<> CCountedPointer<CPlayerGui> CTBaseSingletonNoDefaultAlloc<CPlayerGui>::PClass={&gui,0};
static void* expected;
static void setGui(unsigned sample)
{
    unsigned i=(sample^(sample>>4))%4;
    gui.words[0x160/4]=reinterpret_cast<unsigned long>(drawers[i]);
    expected=drawers[i]+0x28/4;
}

static int step;
class CTCCreatureModeManager {
public: void RemoveMode(unsigned long);
};
static CTCCreatureModeManager manager;
void CTCCreatureModeManager::RemoveMode(unsigned long mode)
{
    assert(this==&manager && mode==30 && step++==0);
}
class CMiniMapDisplay {
public: void UpdateMarkers(bool);
};
void CMiniMapDisplay::UpdateMarkers(bool instant)
{
    assert(this==expected && !instant && step++==1);
}
struct Entry {long type;CTCCreatureModeManager* service;};
struct Creature { unsigned long words[0x44/4]; Entry *first,*last,*capacity; };
struct ObjectPointer {Creature* target;long refs;};
class CCreatureAction_RiseUp {
public:
    unsigned long words[3];
    ObjectPointer* ptr;
    unsigned long rest[0x108/4];
    void Execute(){RemoveUndergroundMode();}
protected:
    void RemoveUndergroundMode();
};
int main()
{
    Creature c={0};
    ObjectPointer block={&c,6};
    CCreatureAction_RiseUp action={0};
    action.ptr=&block;
    c.words[0x24/4]=1UL<<17;
    for (unsigned i=0;i<8192;++i) {
        setGui(i);
        step=0;
        Entry values[33];
        unsigned n=i%33+1, pos=(i/33)%n;
        for(unsigned j=0;j<n;++j) {
            values[j].type=0x31+long(j)-long(pos);
            values[j].service=j==pos?&manager:0;
        }
        c.first=values; c.last=c.capacity=values+n;
        action.Execute();
        assert(step==2 && block.refs==6 && block.target==&c && action.ptr==&block);
    }
    std::puts("008b7640_TEST PASS 8192 present modes and deferred marker updates");
    return 0;
}
