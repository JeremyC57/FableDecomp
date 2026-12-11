#include <stdio.h>
#ifdef FABLE_TEST_LINK_SUBJECT
class CBaseObject;
class CThingAICreature;
class CBaseIntelligentPointer { public: CBaseObject* GetPItem() const; };
template<class T> class CIntelligentPointer : public CBaseIntelligentPointer {};
template<class T> bool __fastcall IS_THING_ALIVE(const T&);
#else
#include "004ab8f0.cpp"
#endif
static unsigned long Creature[64], Handle[2];
static CBaseObject* Item;
static unsigned Reads;
CBaseObject* CBaseIntelligentPointer::GetPItem() const { ++Reads;return Item; }
int main()
{
    for(unsigned i=0;i<4096;++i) {
        Item=i%3 ? reinterpret_cast<CBaseObject*>(Creature) : 0;
        reinterpret_cast<unsigned char*>(Creature)[0x91]=(unsigned char)i;
        Reads=0;
        bool alive=IS_THING_ALIVE(*reinterpret_cast<CIntelligentPointer<CThingAICreature>*>(Handle));
        if(alive!=(Item && !(i&1)) || Reads!=(Item?2u:1u)) return 1;
    }
    puts("4096 smart-pointer liveness scenarios passed");
    puts("004ab8f0_TEST PASS");
    return 0;
}
