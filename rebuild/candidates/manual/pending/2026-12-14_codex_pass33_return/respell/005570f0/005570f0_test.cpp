#define FABLE_TEST_LINK_SUBJECT
#include <assert.h>
#include <stdio.h>
#include <string.h>
#define TEST_OPEN
#define FABLE_RETAIL_REDEFINER_KEY_LIST_PASS33
#define FABLE_RETAIL_CSCROLLABLELIST_VISIBLELIST
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CUIDEF
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CONST_FRONT
#define FABLE_RETAIL_STLP_MAP
#include "engine/NUISystem_CUIDef.h"
#include "engine/CDefPointer.h"
#include "engine/NUISystem_CRedefinerList.h"
template<class T> union Image {
    double alignment;
    unsigned char bytes[sizeof(T)];
    T* get() { return reinterpret_cast<T*>(bytes); }
};
using NUISystem::CRedefinerList;
using NUISystem::CScrollableList;
using NUISystem::CComponent;
class Access : public CRedefinerList {
public:
    void setup(float timer,bool after,bool active,CComponent* target) {
        FadeOutTime=timer;
        RefreshAfterFade=after;
        IsActivated=active;
        PAcceptButton=target;
    }
    float remaining() const { return FadeOutTime; }
    bool active() const { return IsActivated; }
    void warm() {
#ifdef TEST_TICK
        CScrollableList::Update(0);
        ClearList();
#endif
#ifndef TEST_GROUP
        BuildKeyList();
#endif
#ifdef TEST_OPEN
        C2DVector pos;
        pos.X=pos.Y=0;
        HideComponent(0,0,0,pos,0);
        CScrollableList::OnActivate();
#endif
    }
#ifdef TEST_GROUP
    void build() { BuildKeyList(); }
    void bind(const Inputs& inputs) {
        ClearList();
        GenerateListItems(inputs);
        UpdateVisibleList(0,0.2f);
        UpdateUndefinedWarning(0.2f);
    }
#endif
};
static Image<Access> view;
static Image<CComponent> button;
static unsigned builds,clears,baseCalls,positions,hides;
static bool openCase;
static float delta;
static bool binding=true;
#ifndef TEST_GROUP
inline void CRedefinerList::BuildKeyList() {
    if(binding) return;
    assert(this==view.get() && !builds && !clears && baseCalls==unsigned(!openCase));
    if(openCase) assert(IsActivated);
    else assert(FadeOutTime==0);
    ++builds;
}
#ifdef TEST_TICK
inline void CRedefinerList::ClearList() {
    if(binding) return;
    assert(this==view.get() && !builds && baseCalls==1 && !clears && !FadeOutTime);
    ++clears;
}
#endif
#endif
#ifdef TEST_TICK
inline void CScrollableList::Update(float elapsed) {
    if(binding) return;
    assert(this==view.get() && !openCase && !baseCalls && delta==elapsed);
    ++baseCalls;
}
#endif
#ifdef TEST_OPEN
static C2DVector* __fastcall position(CComponent* source,void*,C2DVector* out) {
    assert(source==button.get() && openCase && builds==1 && !positions && !baseCalls);
    ++positions;
    out->X=12.5f;
    out->Y=-7;
    return out;
}
inline void CScrollableList::HideComponent(CComponent* source,float move,float fade,
                                           C2DVector pos,unsigned char alpha) {
    if(binding) return;
    assert(this==view.get() && source==button.get() && !hides && !baseCalls && positions==1);
    assert(!move && !fade && pos.X==12.5f && pos.Y==-7 && alpha==0x60);
    ++hides;
}
inline void CScrollableList::OnActivate() {
    if(binding) return;
    assert(this==view.get() && openCase && !baseCalls && view.get()->active());
    ++baseCalls;
}
#endif
#ifdef TEST_GROUP

#endif
int main() {
#ifdef TEST_GROUP
    runProfileCases();
    warming=true;
    wantSize=3;
    prepare(wantSize);
    PSoundManager=0;
#endif
    view.get()->warm();
    binding=false;
    assert(sizeof(CRedefinerList)==0x190);
#ifdef TEST_OPEN
    void* slots[17]={0};
    slots[16]=(void*)&position;
    void** table=slots;
    memcpy(button.bytes,&table,4);
#endif
    for(unsigned i=0;i<8192;++i) {
#ifdef TEST_TICK
        openCase=false;
        builds=clears=baseCalls=positions=hides=0;
        float start=float(int(i%7)-2)*0.25f;
        delta=float(int((i/7)%7)-1)*0.25f;
        bool after=(i&1)!=0;
        view.get()->setup(start,after,true,0);
        view.get()->CRedefinerList::Update(delta);
        bool expired=start>0 && delta>=start;
        float remaining=expired?0:(start>0?start-delta:start);
        assert(view.get()->remaining()==remaining && baseCalls==1);
        assert(builds==unsigned(expired && after) && clears==unsigned(expired && !after));
#endif
#ifdef TEST_OPEN
        openCase=true;
        builds=clears=baseCalls=positions=hides=0;
        bool active=(i&1)!=0;
        CComponent* target=(i&2)?button.get():0;
        view.get()->setup(0,false,active,target);
        view.get()->CRedefinerList::OnActivate();
        assert(baseCalls==1 && view.get()->active() && builds==unsigned(!active));
        assert(!clears && positions==unsigned(!active && target) && hides==positions);
#endif
    }
#ifdef TEST_GROUP
    puts("00557000_GROUP PASS 8192 triples");
#elif defined(TEST_TICK)
    puts("00557080_TEST PASS 8192");
#else
    puts("005570f0_TEST PASS 8192");
#endif
}
