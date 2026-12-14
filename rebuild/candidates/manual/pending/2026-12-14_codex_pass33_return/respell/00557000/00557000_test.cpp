#define FABLE_TEST_LINK_SUBJECT
#include <assert.h>
#include <stdio.h>
#include <string.h>
#define FABLE_RETAIL_REDEFINER_KEY_LIST_PASS33
#define FABLE_RETAIL_CSCROLLABLELIST_VISIBLELIST
#define FABLE_RETAIL_REDEFINER_LIST_GENERATE_PASS29
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CUIDEF
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CONST_FRONT
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CUSERPROFILEMANAGER_RESETASSIGNEDINPUTS
#define FABLE_RETAIL_CONTROL_SCHEME_PASS32
#define FABLE_RETAIL_CUSERPROFILEMANAGER_PASSIVEINPUTS
#include "engine/CUserProfileManager.h"
#include "engine/NUISystem_CUIDef.h"
#include "engine/CDefPointer.h"
#include "engine/NUISystem_CKeyRedefiner.h"
#include "engine/NUISystem_CRedefinerList.h"
#include "engine/CASoundManager.h"
template<class T> union Image {
    double alignment;
    unsigned char bytes[sizeof(T)];
    T* get() { return reinterpret_cast<T*>(bytes); }
};
typedef std::vector<CActionInputControl> Inputs;
using NUISystem::CRedefinerList;
using NUISystem::CScrollableList;
class Access : public CRedefinerList {
public:
    void build() { BuildKeyList(); }
    void bind(const Inputs& inputs) {
        ClearList();
        GenerateListItems(inputs);
        UpdateVisibleList(0,0.2f);
        UpdateUndefinedWarning(0.2f);
    }
};
static Image<Access> view;
static Image<CUserProfileManager> profile;
static Image<CASoundManager> managers[3];
static CActionInputControl controls[12];
static unsigned step,resets,sounds,wantSize;
static bool warming=true;
CASoundManager* PSoundManager;
static void sequence(unsigned expected) {
    if(!warming) assert(step++==expected);
}
inline CUserProfileManager& __fastcall CUserProfileManager::Get() {
    sequence(1);
    return *profile.get();
}
static void prepare(unsigned n) {
    CActionInputControl* fields[3]={controls,controls+n,controls+12};
    memcpy(profile.bytes+0x54,fields,sizeof fields);
}
#ifdef TEST_GROUP
inline void CUserProfileManager::ResetAssignedInputs() {
    assert(this==profile.get());
    if(warming) return;
    assert(!resets && step==2);
    ++resets;
    prepare(wantSize);
}
#else
inline const Inputs& CUserProfileManager::GetAssignedInputsPassive() {
    assert(this==profile.get());
    sequence(2);
    return AssignedInputsPassive;
}
#endif
inline void CRedefinerList::ClearList() {
    assert(this==view.get());
    sequence(0);
}
inline void CRedefinerList::GenerateListItems(const Inputs& inputs) {
    assert(this==view.get() && &inputs==&profile.get()->AssignedInputsPassive);
    assert(inputs.size()==wantSize && inputs.begin()==controls);
#ifdef TEST_GROUP
    sequence(2);
#else
    sequence(3);
#endif
}
inline void CScrollableList::UpdateVisibleList(float move,float fade) {
    assert(this==view.get() && !move && fade==0.2f);
#ifdef TEST_GROUP
    sequence(3);
#else
    sequence(4);
#endif
}
inline void CRedefinerList::UpdateUndefinedWarning(float time) {
    assert(this==view.get() && time==0.2f);
#ifdef TEST_GROUP
    sequence(4);
#else
    sequence(5);
#endif
}
static void __fastcall gain(CASoundManager* self,void*,unsigned long mask,float amount,float fade) {
    static const unsigned masks[]={0x10,0x80,0x40};
    assert(sounds<3 && self==managers[sounds].get() && mask==masks[sounds]);
    assert(!amount && !fade && self==PSoundManager);
#ifdef TEST_GROUP
    sequence(5+sounds);
#else
    sequence(6+sounds);
#endif
    ++sounds;
    PSoundManager=sounds<3?managers[sounds].get():0;
}
int main() {
    assert(sizeof(CRedefinerList)==0x190 && sizeof(CActionInputControl)==0x1c);
    void* virtuals[47]={0};
    virtuals[46]=(void*)&gain;
    void** table=virtuals;
    for(int i=0;i<3;++i) memcpy(managers[i].bytes,&table,4);
    prepare(0);
    CUserProfileManager& manager=CUserProfileManager::Get();
#ifdef TEST_GROUP
    manager.ResetAssignedInputs();
#endif
    view.get()->bind(manager.GetAssignedInputsPassive());
    warming=false;
    for(unsigned i=0;i<8192;++i) {
        step=resets=sounds=0;
        bool enabled=(i&1)!=0;
        bool empty=(i&2)!=0;
        wantSize=(i/4)%12+1;
#ifdef TEST_GROUP
        prepare(empty?0:wantSize);
#else
        if(empty) wantSize=0;
        prepare(wantSize);
#endif
        PSoundManager=enabled?managers[0].get():0;
        view.get()->build();
        assert(sounds==(enabled?3u:0u) && !PSoundManager);
#ifdef TEST_GROUP
        assert(step==5+sounds && resets==unsigned(empty));
#else
        assert(step==6+sounds);
#endif
    }
#ifdef TEST_GROUP
    puts("00557000_GROUP PASS 8192");
#else
    puts("00557000_TEST PASS 8192");
#endif
}
