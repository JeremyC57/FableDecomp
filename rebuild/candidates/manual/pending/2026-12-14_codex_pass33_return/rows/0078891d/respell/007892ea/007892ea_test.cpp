#define FABLE_TEST_LINK_SUBJECT
#include <cstdio>
#include <cstdlib>
#include "007892ea.cpp"
template<class T> union Storage {unsigned long align;unsigned char bytes[sizeof(T)];T* get(){return reinterpret_cast<T*>(bytes);}};
static Storage<CThing> actor;
static Storage<CTCCreatureModeManager> manager;
static NCreatureMode::EMode modeType;
static unsigned modeChecks;
class ModeFixture {
public:
    virtual ~ModeFixture(){}
    virtual NCreatureMode::EMode GetType() const{++modeChecks;return modeType;}
};
static ModeFixture mode;
inline CTCCreatureModeManager::CModeBase& CTCCreatureModeManager::GetCurrentMode()const{
    if(this!=manager.get())std::abort();return *reinterpret_cast<CModeBase*>(&mode);
}
int main(){
    typedef std::pair<ETCInterfaceType,CTCBase*> Link;
    Link entry(TCI_ENTITY_MODE_MANAGER,manager.get());
    Link** table=reinterpret_cast<Link**>(actor.bytes+0x44);table[0]=&entry;table[1]=table[2]=&entry+1;
    unsigned cases=0;
    for(unsigned repeat=0;repeat<64;++repeat)for(unsigned modeValue=0;modeValue<128;++modeValue)
        for(unsigned present=0;present<2;++present){
            *reinterpret_cast<unsigned long*>(actor.bytes+0x20+(TCI_ENTITY_MODE_MANAGER/32)*4)=present?1ul<<(TCI_ENTITY_MODE_MANAGER%32):0;
            modeType=static_cast<NCreatureMode::EMode>(modeValue);
            unsigned before=modeChecks;bool actual=CThingFilter_IsAffectedByTraps()(*actor.get());
            if(actual!=(present==0 || modeType!=NCreatureMode::MODE_HIT_BY_EPIC_SPELL) || modeChecks!=before+present)return 1;
            ++cases;
        }
    std::printf("007892ea_TEST PASS %u direct trap-mode queries\n",cases);return 0;
}
