#ifdef FABLE_CACHED_MODEL_ONLY
#include <cassert>
#include <cstdio>
#include <list>

namespace CachedAnimsFixture {
struct C3DSkeletalMorph { int id; };

class MorphPointer
{
    const C3DSkeletalMorph* value;
public:
    explicit MorphPointer(const C3DSkeletalMorph* v) : value(v) { }
    bool IsNull() const { return value==0; }
    const C3DSkeletalMorph* Get() const { return value; }
};

struct CTCSkeletalMorph
{
    const C3DSkeletalMorph* morph;
    mutable unsigned calls;
    MorphPointer GetPSkeletalMorph() const { ++calls; return MorphPointer(morph); }
};

struct CThing
{
    const CTCSkeletalMorph* appearance;
    bool PeekTC(const CTCSkeletalMorph** out) const
    {
        *out = appearance;
        return appearance != 0;
    }
};

struct C3DAnimationBlendState
{
    float blend;
    const C3DSkeletalMorph* morph;
    void SetSkeletalMorph(const MorphPointer& value) { morph = value.Get(); }
};

class CAnimateThing
{
public:
    int CurrentAnim;
    std::list<int> DelayedAnimQueue;
    CThing ParentThing;
    mutable C3DAnimationBlendState StartAnimState, EndAnimState;
    mutable unsigned interpolation_calls;

    C3DAnimationBlendState CalcInterpolatedMeshAnim(int current, int delayed, float amount) const
    {
        ++interpolation_calls;
        assert(current == 15 && delayed == 27);
        C3DAnimationBlendState state = { amount, 0 };
        return state;
    }

    const CThing& GetParentThing() const { return ParentThing; }

    void CalcCachedAnims() const;

};

#define FABLE_MODEL_0070E2A0
#include "0070e2a0.cpp"
int run()
{
    C3DSkeletalMorph morph = { 42 };
    CTCSkeletalMorph component = { 0, 0 };
    CAnimateThing animated;
    animated.CurrentAnim = 15;
    animated.DelayedAnimQueue.push_back(27);
    animated.DelayedAnimQueue.push_back(90);
    for (unsigned i = 0; i < 3; ++i) {
        component.morph = i == 2 ? &morph : 0;
        component.calls = 0;
        animated.ParentThing.appearance = i == 0 ? 0 : &component;
        animated.interpolation_calls = 0;
        animated.StartAnimState.morph = &morph;
        animated.EndAnimState.morph = &morph;
        animated.CalcCachedAnims();
        assert(animated.interpolation_calls == 2);
        assert(animated.StartAnimState.blend == 0.0f && animated.EndAnimState.blend == 1.0f);
        assert(animated.StartAnimState.morph == component.morph &&
               animated.EndAnimState.morph == component.morph);
        assert(component.calls == (i == 0 ? 0U : i == 1 ? 1U : 3U));
    }
    std::puts("0070e2a0_TEST PASS");
    return 0;
}

}
int main() { return CachedAnimsFixture::run(); }

#else
#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN_FORCEINLINE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_CONVERT
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_CONVERT_ASSIGN
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RELEASE_ISNULL
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN_EARLY_RETURN
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_COUNT
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_FROM_RAW
#define FABLE_RETAIL_CANIMATETHING_CACHE_BINDINGS_PASS32
#define FABLE_RETAIL_C3DANIMATIONSTATE
#define FABLE_RETAIL_C3DANIMATIONSTATE_ORIGINAL_CTORS_PASS23
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_CTOR
#define FABLE_RETAIL_C3DANIMATIONSTATEALPHA
#define FABLE_RETAIL_C3DANIMATIONSTATEALPHA_INDEX_CTOR
#define FABLE_RETAIL_C3DANIMATIONTRANSITIONSTATE
#define FABLE_RETAIL_C3DANIMATIONTRANSITIONSTATE_INTERPOLATE
#define FABLE_RETAIL_C3DANIMATIONTRANSITIONSTATE_SETTERS
#define FABLE_RETAIL_C3DANIMATIONBLENDSTATE_TYPED_DATA
#define FABLE_RETAIL_C3DANIMATIONBLENDSTATE_SHAREDDATA
#define FABLE_RETAIL_C3DANIMATIONBLENDSTATE_CTOR_BODY_PASS26
#define FABLE_RETAIL_C3DANIMATIONBLENDSTATE_GENERATED_SPECIALS_PASS23
#define FABLE_RETAIL_C3DANIMATIONBLENDSTATE_ADDCOMBINATIONBLEND
#define FABLE_RETAIL_CRESOURCE_RESOURCELIST
#define FABLE_RETAIL_CMESHDATABANKENTRY
#define FABLE_RETAIL_CMESHDATABANK_BASES
#define FABLE_RETAIL_CBANKFILE_ENTRYQUERY
#define FABLE_RETAIL_C3DANIMATIONINFO
#define FABLE_RETAIL_C3DANIMATIONINFO_ISLOADED
#define FABLE_RETAIL_CANIMSET_MESHANIM
#define FABLE_RETAIL_CANIMSET_GETMESHANIM_INLINE_BODY
#define FABLE_RETAIL_CANIMATETHING_CACHE_UPDATE_PASS32
#define FABLE_RETAIL_CANIMATETHING_CALCCACHEDANIMS
#define FABLE_RETAIL_CANIMATETHING_PROGRESSFROMALPHA
#define FABLE_RETAIL_CANIMATETHING_GETMESHBANK
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_WORLD
#define FABLE_RETAIL_CMAINGAMECOMPONENT_GETWORLD
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_MESH_BANK
#define FABLE_RETAIL_CMESHDATABANK_PEEKANIMATION
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#define FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26
#define FABLE_RETAIL_STLP_STABLE_SORT_AUX_DECL
#define FABLE_RETAIL_GFWORLD3DDISTANCE_SMALLER_DECL
#define FABLE_RETAIL_CANIMSETITPRIORITYLESSTHAN
#define FABLE_RETAIL_C3DANIMATIONBLENDSTATE_SHAREDDATA
#define FABLE_RETAIL_C3DANIMATIONBLENDSTATE_ACCESSORS
#define FABLE_RETAIL_C3DANIMATIONSTATEALPHA
#define FABLE_RETAIL_C3DANIMATIONSTATE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_CONVERT
#define FABLE_RETAIL_C3DANIMATIONSTATE_ACCESSORS
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_ASSERT_DEAD_ARM
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RELEASE_ISNULL
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_COUNT
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_C3DANIMATIONBLENDSTATE_TYPED_DATA
#define FABLE_RETAIL_C3DANIMATIONBLENDSTATE_GENERATED_SPECIALS_PASS23
#define FABLE_RETAIL_C3DANIMATIONBLENDSTATE_SETSKELETALMORPH
#define FABLE_RETAIL_CANIMATETHING_CALCCACHEDANIMS
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CONST_FRONT
#include "rebuild_abi.h"
#include "fable_compiler.h"
#include "stlport/fable_containers.h"
#include "engine/C3DAnimationTransitionState.h"
#include "engine/C3DAnimationStateAlpha.h"
#include "engine/C3DAnimationBlendState.h"
#include "engine/CAnimSet.h"
#include "engine/CAnimateThing.h"
#include "engine/C3DAnimationInfo.h"
#include "engine/CMeshDataBank.h"
#include "engine/CWorld.h"
#include "engine/CMainGameComponent.h"
#include "engine/C3DVector.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "stlport/fable_algorithm.h"
#include "engine/GFWorldDistance.h"
#include "engine/CAnimSetItPriorityLessThan.h"
#include "engine/CAnimateThing_GetMeshBank.h"

#define FABLE_RETAIL_CDISPLAYENGINE_FADERANGERATIO
#include "engine/CDisplayEngine.h"                                  // GamePrimitiveDefaultFadeRangeRatio 0x013B8774
extern bool g_AnimationLOD;                                         // 0x01380BDA (name descriptive)
namespace NGlobalConsole { extern bool EnableCombinationAnimations; } // 0x013756F7 (name from ONE source: Ego_d.pdb publics
                                                                    //   ?EnableCombinationAnimations@NGlobalConsole@@3_NA, no address; placed by its neighbours 0x013756F4 / F5,
                                                                    //   bound NGlobalConsole::DrawProximityFadeOutMeshes / CombatParticleEffects -- an open doubt, see NOTES)
namespace NGlobalConsole { extern bool EnableAnimationLoadingStallReductionTechnique; }

#define FABLE_RETAIL_CTCSKELETALMORPH_GETTER_PASS32
#include "engine/CTCSkeletalMorph.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef std::list<CAnimSet>::const_iterator AnimIterator;
extern const float DELTA_NOTIONAL_ZERO=0.001f;
float CDisplayEngine::GamePrimitiveDefaultFadeRangeRatio;
struct FadeRangeRatio : CDisplayEngine {static void Set(float ratio){GamePrimitiveDefaultFadeRangeRatio=ratio;}};
bool g_AnimationLOD;
namespace NGlobalConsole {bool EnableCombinationAnimations;}
struct WorldCentre {virtual C3DVector Centre() const {return C3DVector(0,0,0);}};
static WorldCentre centre;static unsigned worldSlots[9];
static unsigned game[12],world[4096],bank[0x38c/4],resources[128],morphStorage[9],morphToken;
CMainGameComponent* CMainGameComponent::PMainGameComponent=reinterpret_cast<CMainGameComponent*>(game);
struct CacheReference:public CIVCountedPointeeBase {
    unsigned deleted;
    unsigned spare[5];
    virtual void Delete() const {++const_cast<CacheReference*>(this)->deleted;}
    void init(unsigned count){IVRefCount=count;deleted=0;memset(spare,0,sizeof(spare));}
    unsigned count()const{return IVRefCount;}
    void acquire(){++IVRefCount;}
};
static CacheReference previous[2],result[2];
static unsigned anim[0xbc/4],thing[128],endpoints[2],calls,reads,morphs,touches,validTimes,lodCalls,firstIndex[2],lastIndex[2],combinations[16],combinationCalls;
static float firstTime[2],lastTime[2],combinationTimes[16];
static unsigned ref[3],namePair[6],initialRef;
static bool nearLod;
static CacheReference*& slot(C3DAnimationBlendState* p){return reinterpret_cast<CacheReference**>(p)[1];}
#if !defined(FABLE_TEST_WITH_NATIVE_ANIMATION_VIRTUALS) && !defined(FABLE_TEST_WITH_STATE_OWNERS)
#define ANIMATION_FIXTURE inline
#define FABLE_TEST_ANIMATION_STANDALONE
#else
#define ANIMATION_FIXTURE
#endif
// A test entry point in the public member forwards to the exact private linker name.
#ifndef FABLE_TEST_WITH_ANIMATION_CACHED_CALLER
ANIMATION_FIXTURE void CAnimateThing::GetPMeshAnims(C3DAnimationBlendState** start,C3DAnimationBlendState** end) const {
    CalcCachedAnims();*start=&StartAnimState;*end=&EndAnimState;
}
#else
namespace NGlobalConsole {bool EnableAnimationLoadingStallReductionTechnique;}
#endif
#ifndef FABLE_TEST_WITH_NATIVE_ANIMATION_VIRTUALS
ANIMATION_FIXTURE CBaseClass::CBaseClass(){}
#endif
#ifndef FABLE_TEST_WITH_NATIVE_ANIMATION_VIRTUALS
ANIMATION_FIXTURE CBaseClass::~CBaseClass(){}
#endif
#ifndef FABLE_TEST_WITH_NATIVE_ANIMATION_VIRTUALS
ANIMATION_FIXTURE void CIVCountedPointeeBase::Delete()const{delete this;}
#endif
#ifndef FABLE_TEST_WITH_NATIVE_ANIMATION_VIRTUALS
ANIMATION_FIXTURE C3DAnimationStateBase::EType C3DAnimationState::GetType()const{return TYPE_ANIMATION_STATE;}
#endif
#ifndef FABLE_TEST_WITH_STATE_OWNERS
ANIMATION_FIXTURE const C3DAnimationState& C3DAnimationState::FindFirstAnimation()const{return *this;}
ANIMATION_FIXTURE const C3DAnimationState& C3DAnimationState::FindDominantAnimation()const{return *this;}
#endif
#ifndef FABLE_TEST_WITH_NATIVE_ANIMATION_VIRTUALS
ANIMATION_FIXTURE void C3DAnimationState::Validate(){}
#endif
#ifndef FABLE_TEST_WITH_ALPHA_OWNERS
ANIMATION_FIXTURE C3DAnimationStateBase::EType C3DAnimationStateAlpha::GetType()const{return TYPE_ANIMATION_STATE_ALPHA;}
ANIMATION_FIXTURE void C3DAnimationStateAlpha::Validate(){}
#endif
#ifndef FABLE_TEST_WITH_TRANSITION_DESTRUCTOR
ANIMATION_FIXTURE C3DAnimationTransitionState::~C3DAnimationTransitionState(){}
#endif

#ifndef FABLE_TEST_WITH_STATE_OWNERS
ANIMATION_FIXTURE C3DAnimationTransitionState::C3DAnimationTransitionState(const CIVCountedPointer<C3DAnimationStateBase>& a,const CIVCountedPointer<C3DAnimationStateBase>& b,float p):StartState(a),EndState(b),Progress(p){}
#endif
#ifndef FABLE_TEST_WITH_NATIVE_ANIMATION_VIRTUALS
ANIMATION_FIXTURE C3DAnimationStateBase::EType C3DAnimationTransitionState::GetType()const{return TYPE_ANIMATION_TRANSITION_STATE;}
#endif
#ifndef FABLE_TEST_WITH_NATIVE_ANIMATION_VIRTUALS
ANIMATION_FIXTURE const C3DAnimationState& C3DAnimationTransitionState::FindFirstAnimation()const{return StartState->FindFirstAnimation();}
#endif
#ifndef FABLE_TEST_WITH_NATIVE_ANIMATION_VIRTUALS
ANIMATION_FIXTURE const C3DAnimationState& C3DAnimationTransitionState::FindDominantAnimation()const{return (Progress<=.5f?StartState:EndState)->FindFirstAnimation();}
#endif
#ifndef FABLE_TEST_WITH_NATIVE_ANIMATION_VIRTUALS
ANIMATION_FIXTURE void C3DAnimationTransitionState::Validate(){}
#endif
#ifndef FABLE_TEST_WITH_ANIMATION_DURATION
ANIMATION_FIXTURE float CAnimSet::GetInterpolatedTime(float alpha,long index)const{
    ++validTimes;return 8192.0f*alpha+4.0f*Anims[index]+float(index);
}
#endif
#ifndef FABLE_TEST_WITH_ANIMATION_BLEND_STORAGE
ANIMATION_FIXTURE void C3DAnimationBlendState::SetBaseAnimation(const CIVCountedPointer<C3DAnimationStateBase>& state){
    assert(calls<2);unsigned i=calls++;
    const C3DAnimationState& first=state->FindFirstAnimation();
    const C3DAnimationState& last=state->FindDominantAnimation();
    firstIndex[i]=first.AnimationIndex;lastIndex[i]=last.AnimationIndex;firstTime[i]=first.AnimationTime;lastTime[i]=last.AnimationTime;
    assert(slot(this)==0);slot(this)=result+i;result[i].acquire();
}
#endif
#ifdef FABLE_TEST_WITH_NATIVE_SETTER
#ifdef FABLE_TEST_WITH_ANIMATION_BLEND_STORAGE
static unsigned blendEntries[2][8][5],allocatedBlendCount;
void C3DAnimationBlendState::MakeOwnCopyOfData(){
    if(!slot(this)){
        assert(allocatedBlendCount<2);unsigned i=allocatedBlendCount++;
        slot(this)=result+i;result[i].acquire();
        unsigned* data=reinterpret_cast<unsigned*>(result+i);
        data[2]=0;data[3]=data[4]=reinterpret_cast<unsigned>(blendEntries[i]);data[5]=reinterpret_cast<unsigned>(blendEntries[i]+8);
    }
    if(this==reinterpret_cast<C3DAnimationBlendState*>(anim+0x68/4)||this==reinterpret_cast<C3DAnimationBlendState*>(anim+0x70/4)){
        assert(morphs<2);endpoints[morphs++]=reinterpret_cast<unsigned>(this);
    }
}
#else
void C3DAnimationBlendState::MakeOwnCopyOfData() {
    assert(morphs<2);unsigned i=morphs++;endpoints[i]=reinterpret_cast<unsigned>(this);
    if(!slot(this)){slot(this)=result+i;result[i].acquire();}
    assert(slot(this)==result+i);
}
#endif
#else
ANIMATION_FIXTURE void C3DAnimationBlendState::SetSkeletalMorph(const CCountedPointer<const C3DSkeletalMorph>& p){
    assert(morphs<2 && reinterpret_cast<const void*>(&*p)==&morphToken && (!morphStorage[8] || ref[0]>=initialRef+1));
    endpoints[morphs]=reinterpret_cast<unsigned>(this);++morphs;
}
#endif
#ifdef FABLE_TEST_WITH_NATIVE_GETTER
void CTCSkeletalMorph::CalculateSkeletalMorph()const{assert(this==reinterpret_cast<const CTCSkeletalMorph*>(morphStorage));++reads;}
#else
ANIMATION_FIXTURE const CCountedPointer<C3DSkeletalMorph> CTCSkeletalMorph::GetPSkeletalMorph()const{
    ++reads;assert(this==reinterpret_cast<const CTCSkeletalMorph*>(morphStorage));return PSkeletalMorph;
}
#endif
#ifdef FABLE_TEST_WITH_NATIVE_ANIMATION_FILES
static unsigned nativeInfo[128][10],nativeData[128][15],nativeTask[128][18],nativeBank[96];
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(void*);
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void*);
static unsigned pendingPolls;
static unsigned address(const void* p);
#ifdef FABLE_TEST_WITH_ANIMATION_SERVICE_STORAGE
static unsigned* nativePointers[128];
#ifdef FABLE_TEST_WITH_ANIMATION_TOUCH
static unsigned touchLists[128][16];
static unsigned nativeTouchMoves,nativeQueuedRequests;
#endif
static void initialiseNativeAnimationBank(){
    bank[0x380/4]=address(nativePointers);bank[0x384/4]=bank[0x388/4]=address(nativePointers+128);
    for(unsigned index=0;index<128;++index){
    unsigned* info=nativeInfo[index];unsigned* data=nativeData[index];unsigned* task=nativeTask[index];
    bool loaded=index%3!=0;bool queued=(index&1)!=0;
    info[3]=address(data);data[10]=loaded&&!queued?address(resources):0;
    data[12]=queued?address(task):0;task[10]=address(nativeBank);
    reinterpret_cast<unsigned char*>(task)[0x44]=loaded;
    reinterpret_cast<unsigned char*>(task)[0x46]=1;
        nativePointers[index]=info;
#ifdef FABLE_TEST_WITH_ANIMATION_TOUCH
        unsigned* list=touchLists[index];unsigned* sentinel=list+1;
        data[2]=address(list);data[3]=data[4]=address(sentinel);sentinel[3]=sentinel[4]=address(data);
#endif
#ifdef FABLE_TEST_WITH_ANIMATION_DURATION
        reinterpret_cast<float*>(info)[4]=reinterpret_cast<float*>(info)[5]=4.0f*index;
#endif
    }
}
#else
ANIMATION_FIXTURE const C3DAnimationInfo* CMeshDataBank::PeekAnimation(unsigned long index)const {
    assert(this==reinterpret_cast<const CMeshDataBank*>(bank) && index<128);
    unsigned* info=nativeInfo[index];unsigned* data=nativeData[index];unsigned* task=nativeTask[index];
    bool loaded=index%3!=0;bool queued=(index&1)!=0;
    info[3]=address(data);data[10]=loaded&&!queued?address(resources):0;
    data[12]=queued?address(task):0;task[10]=address(nativeBank);
    reinterpret_cast<unsigned char*>(task)[0x44]=loaded;
    reinterpret_cast<unsigned char*>(task)[0x46]=1;
    if(queued)++pendingPolls;
    return reinterpret_cast<const C3DAnimationInfo*>(info);
}
#endif
#else
ANIMATION_FIXTURE const C3DAnimationInfo* CMeshDataBank::PeekAnimation(unsigned long index)const {
    assert(this==reinterpret_cast<const CMeshDataBank*>(bank) && index<128);return reinterpret_cast<const C3DAnimationInfo*>(resources+index);
}
ANIMATION_FIXTURE bool C3DAnimationInfo::IsLoaded()const {return (reinterpret_cast<const unsigned*>(this)-resources)%3!=0;}
#endif
#ifndef FABLE_TEST_WITH_ANIMATION_TOUCH
ANIMATION_FIXTURE void C3DAnimationInfo::TouchAnimation()const {assert(IsLoaded());++touches;}
#endif
#ifndef FABLE_TEST_WITH_ANIMATION_BLEND_STORAGE
ANIMATION_FIXTURE void C3DAnimationBlendState::AddCombinationBlend(const C3DAnimationStateAlpha& state){
    assert(combinationCalls<16);combinations[combinationCalls]=state.AnimationIndex;combinationTimes[combinationCalls++]=state.AnimationTime;
}
#endif
#ifndef FABLE_TEST_WITH_ANIMATION_SERVICE_STORAGE
ANIMATION_FIXTURE const C3DVector& CThing::GetPos()const{return *reinterpret_cast<const C3DVector*>(thing+32);}
ANIMATION_FIXTURE bool FABLE_FASTCALL GFWorld3DDistanceSmallerThan(const C3DVector&,const C3DVector& p,float d){
    assert(&p==reinterpret_cast<C3DVector*>(thing+32) && d==(CDisplayEngine::GetGamePrimitiveDefaultFadeRangeRatio()+1)*24);++lodCalls;return nearLod;
}
#endif
#ifndef FABLE_TEST_WITH_ANIMATION_SORT
namespace std {
template<> ANIMATION_FIXTURE void vector<AnimIterator>::reserve(unsigned n){
    if(n<=unsigned(_M_end_of_storage._M_data-_M_start))return;
    AnimIterator* store=(AnimIterator*)::operator new(sizeof(AnimIterator)*n);
    unsigned count=size();if(count)memcpy(store,_M_start,count*sizeof(AnimIterator));
    ::operator delete(_M_start);_M_start=store;_M_finish=store+count;_M_end_of_storage._M_data=store+n;
}
template<> ANIMATION_FIXTURE void FABLE_FASTCALL __stable_sort_aux(AnimIterator* first,AnimIterator* last,AnimIterator*,int*,CAnimSetItPriorityLessThan){
    if(first==last)return;
    for(AnimIterator* scan=first+1;scan!=last;++scan){
        AnimIterator current=*scan;AnimIterator* pos=scan;
        while(pos!=first && reinterpret_cast<const long*>(&**(pos-1))[0x4c/4]>reinterpret_cast<const long*>(&*current)[0x4c/4]){*pos=*(pos-1);--pos;}
        *pos=current;
    }
}
}
#endif
struct Node {Node* next;Node* prev;unsigned data[0x54/4];};
static Node heads[4],transitionNodes[3],comboNodes[2],lateNodes[2],delayed;
static short ids[8][2];
static float weights[8][4];
static unsigned address(const void* p){return reinterpret_cast<unsigned>(p);}
#ifdef FABLE_TEST_WITH_ANIMATION_SORT
static void verifyNativeAnimationOrder(){
    Node nodes[97];AnimIterator expected[97];std::vector<AnimIterator> sorted;
    unsigned state=0x17f320c1;
    for(unsigned trial=0;trial<8192;++trial){
        unsigned count=trial%97;
        sorted.clear();sorted.reserve(count);
        for(unsigned i=0;i<count;++i){
            state=1664525u*state+1013904223u;
            nodes[i].data[0x4c/4]=(trial&1)?state%7:state;
            AnimIterator entry;
            Node* current=nodes+i;memcpy(&entry,&current,sizeof(current));sorted.push_back(entry);
            unsigned j=i;
            while(j && reinterpret_cast<const long*>(&*expected[j-1])[0x4c/4]>long(nodes[i].data[0x4c/4])){
                expected[j]=expected[j-1];--j;
            }
            expected[j]=entry;
        }
        std::stable_sort(sorted.begin(),sorted.end(),CAnimSetItPriorityLessThan());
        assert(sorted.size()==count);
        for(i=0;i<count;++i)assert(sorted[i]==expected[i]);
    }
    puts("8192 native animation stable sorts, including duplicate priorities and 96-element runs");
}
#endif
static void list(unsigned& member,Node& head,Node* nodes,unsigned n){
    member=address(&head);head.next=n?nodes:&head;head.prev=n?nodes+n-1:&head;
    for(unsigned i=0;i<n;++i){nodes[i].prev=i?nodes+i-1:&head;nodes[i].next=i+1<n?nodes+i+1:&head;}
}
static void setup(unsigned* p,unsigned set,unsigned n,unsigned index,unsigned priority){
    memset(p,0,0x54);ids[set][0]=short(index);ids[set][1]=short(index+1);
    weights[set][0]=weights[set][1]=.25f;weights[set][2]=weights[set][3]=.75f;
    p[1]=address(ids[set]);p[2]=p[3]=address(ids[set]+n);
    p[4]=address(weights[set]);p[5]=p[6]=address(weights[set]+2*n);
    reinterpret_cast<float*>(p)[0x2c/4]=reinterpret_cast<float*>(p)[0x30/4]=.75f;
    p[0x4c/4]=priority;
#ifdef FABLE_TEST_WITH_ANIMATION_DURATION
    reinterpret_cast<float*>(p)[0x1c/4]=.75f;
    reinterpret_cast<float*>(p)[0x20/4]=.25f;
    reinterpret_cast<unsigned char*>(p)[0x51]=(index%3==0)?0:(index%3==1)?1:5;
#endif
}
#ifdef FABLE_TEST_ANIMATION_STANDALONE
static void checkStandaloneAnimationServices(){
    CBaseClass base;
    C3DAnimationBlendState blend;
    C3DAnimationState state(19,3.0f);
    C3DAnimationStateAlpha alpha(5,1.0f,.5f);
    CIVCountedPointer<C3DAnimationStateBase> first(new C3DAnimationState(state));
    CIVCountedPointer<C3DAnimationStateBase> second(new C3DAnimationState(state));
    C3DAnimationTransitionState transition(first,second,1.0f);
    assert(&transition.FindFirstAnimation()==&transition.FindDominantAnimation() || transition.FindDominantAnimation().AnimationIndex==19);
    assert(state.GetType()==C3DAnimationStateBase::TYPE_ANIMATION_STATE && alpha.GetType()==C3DAnimationStateBase::TYPE_ANIMATION_STATE_ALPHA);
    result[0].init(7);calls=0;blend.SetBaseAnimation(first);assert(slot(&blend)==result && result[0].count()==8);
    combinationCalls=0;blend.AddCombinationBlend(alpha);assert(combinationCalls==1 && combinations[0]==5);
    setup(anim,0,1,17,0);
    const C3DAnimationStateAlpha check=reinterpret_cast<const CAnimSet*>(anim)->GetFirstMeshAnim(1.0f);
    assert(check.AnimationIndex==17 && check.AnimationTime==8260.0f);
    const C3DAnimationInfo* info=reinterpret_cast<const CMeshDataBank*>(bank)->PeekAnimation(5);
    assert(info->IsLoaded());info->TouchAnimation();
    const C3DVector& pos=reinterpret_cast<const CThing*>(thing)->GetPos();
    nearLod=true;FadeRangeRatio::Set(0);assert(GFWorld3DDistanceSmallerThan(pos,pos,24.0f));
    std::vector<AnimIterator> data;data.reserve(5);
    std::__stable_sort_aux(data.begin(),data.end(),data.begin(),static_cast<int*>(0),CAnimSetItPriorityLessThan());
    morphStorage[7]=address(&morphToken);morphStorage[8]=0;
    const CCountedPointer<C3DSkeletalMorph> raw=reinterpret_cast<const CTCSkeletalMorph*>(morphStorage)->GetPSkeletalMorph();
    CCountedPointer<const C3DSkeletalMorph> morph(raw);morphs=0;blend.SetSkeletalMorph(morph);assert(morphs==1);
}
#endif
static float expectedAnimationTime(unsigned index,bool secondClip,unsigned endpoint){
#ifdef FABLE_TEST_WITH_ANIMATION_DURATION
    return (endpoint?3.0f:1.0f)*index;
#else
    return 4.0f*index+(endpoint?8192.0f:0.0f)+float(secondClip);
#endif
}
int main(){
#ifdef FABLE_TEST_WITH_ANIMATION_SORT
    verifyNativeAnimationOrder();
#endif
#ifdef FABLE_TEST_ANIMATION_STANDALONE
    checkStandaloneAnimationServices();
#endif

#ifdef FABLE_TEST_WITH_NATIVE_ANIMATION_FILES
    InitializeCriticalSection(nativeBank+0x14c/4);
#ifdef FABLE_TEST_WITH_ANIMATION_SERVICE_STORAGE
    initialiseNativeAnimationBank();
#endif
#endif
    worldSlots[8]=(*reinterpret_cast<unsigned**>(&centre))[0];world[0]=address(worldSlots);game[0x24/4]=address(world);world[0x3c/4]=address(bank);
    for(unsigned i=0;i<8192;++i){
        memset(anim,0,sizeof(anim));memset(thing,0,sizeof(thing));
        unsigned n=i%3,id=4+(i%19),t=(i/3)%4,c=(i/12)%3,l=(i/36)%3;
#ifdef FABLE_TEST_WITH_ANIMATION_TOUCH
        for(unsigned entry=0;entry!=128;++entry)touchLists[entry][11]=i+1;
#endif
        unsigned geometry=(i/108)%3,old=(i/324)%4,mp=(i/7)%3;
        setup(anim,0,n,id,0);for(unsigned k=0;k<3;++k)setup(transitionNodes[k].data,k+1,1,32+2*k,k);
        for(k=0;k<2;++k){setup(comboNodes[k].data,k+4,1,40+k,3-k);setup(lateNodes[k].data,k+6,1,64+k,3-k);}
        list(anim[0x54/4],heads[0],transitionNodes,t);list(anim[0x58/4],heads[1],comboNodes,c);
        list(anim[0x60/4],heads[2],&delayed,1);list(delayed.data[0],heads[3],lateNodes,l);
        anim[0xa0/4]=address(thing);nearLod=geometry!=2;g_AnimationLOD=(i&8)!=0;
        if(geometry)thing[0x20/4]|=4;FadeRangeRatio::Set(float(i%16));
#ifdef FABLE_TEST_WITH_ANIMATION_SERVICE_STORAGE
        thing[0x60/4]=address(thing+29);
        reinterpret_cast<float*>(thing)[32]=nearLod?1.0f:8192.0f;
#endif
        namePair[0]=4;namePair[1]=0;namePair[2]=120;namePair[3]=address(morphStorage);namePair[4]=133;namePair[5]=0;
        thing[0x44/4]=address(namePair);thing[0x48/4]=thing[0x4c/4]=address(namePair+6);
        if(mp)thing[0x2c/4]=0x1000000;
        morphStorage[3]=i&1;initialRef=5+i%17;ref[0]=initialRef;ref[1]=ref[2]=0;morphStorage[7]=mp==2?address(&morphToken):0;morphStorage[8]=(i&2)?address(ref):0;
        for(k=0;k<2;++k){previous[k].init((old&2)?1:5);result[k].init(11);anim[(0x6c+8*k)/4]=(old&1)?address(previous+k):0;}
        calls=reads=morphs=lodCalls=touches=validTimes=combinationCalls=0;
#ifdef FABLE_TEST_WITH_ANIMATION_BLEND_STORAGE
        allocatedBlendCount=0;
#endif
#ifdef FABLE_TEST_WITH_ANIMATION_CACHED_CALLER
        anim[0x98/4]=1+i;anim[0x9c/4]=i;
#endif
        NGlobalConsole::EnableCombinationAnimations=(i&1)!=0;
        C3DAnimationBlendState* start=0;C3DAnimationBlendState* end=0;
        reinterpret_cast<CAnimateThing*>(anim)->GetPMeshAnims(&start,&end);
#ifdef FABLE_TEST_WITH_ANIMATION_CACHED_CALLER
        assert(anim[0x9c/4]==i+1);C3DAnimationBlendState *repeatStart=0,*repeatEnd=0;
        reinterpret_cast<CAnimateThing*>(anim)->GetPMeshAnims(&repeatStart,&repeatEnd);
        assert(start==repeatStart && end==repeatEnd);
#endif
        assert(address(start)==address(anim)+0x68 && address(end)==address(anim)+0x70);
        #ifdef FABLE_TEST_WITH_NATIVE_GETTER
        assert(reads==unsigned(mp!=0 && (i&1)) && morphStorage[3]==unsigned(!mp && (i&1)));
#else
        assert(reads==(mp==2?3u:mp?1u:0u));
#endif
        #ifdef FABLE_TEST_WITH_ANIMATION_BLEND_STORAGE
        assert(morphs==(mp==2?2u:0u));
#else
        assert(calls==(n?2u:0u) && morphs==(mp==2?2u:0u));
#endif
        unsigned retained=0;bool hasData=n!=0;
#ifdef FABLE_TEST_WITH_ANIMATION_CACHED_CALLER
        const unsigned retainedByLast=1;
#else
        const unsigned retainedByLast=0;
#endif
#ifdef FABLE_TEST_WITH_NATIVE_SETTER
        if(morphs){hasData=true;retained=morphStorage[8]?2:0;
            for(k=0;k!=2;++k){const unsigned* shared=reinterpret_cast<const unsigned*>(result+k);
                assert(shared[6]==(retained?address(&morphToken):0)&&shared[7]==(retained?address(ref):0));}}
#endif
        assert(ref[0]==initialRef+retained);
        if(morphs)assert(endpoints[0]==address(start)&&endpoints[1]==address(end));
        #ifndef FABLE_TEST_WITH_ANIMATION_SERVICE_STORAGE
        assert(lodCalls==(geometry&&g_AnimationLOD?2u:0u));
#endif
        const unsigned actualT=geometry==2&&g_AnimationLOD?0:t;
        unsigned combPer=0,expectedCombo[4];
        if(NGlobalConsole::EnableCombinationAnimations){for(k=c;k>0;--k)if((39+k)%3)expectedCombo[combPer++]=39+k;
            for(k=l;k>0;--k)if((63+k)%3)expectedCombo[combPer++]=63+k;}
        #ifdef FABLE_TEST_WITH_ANIMATION_TOUCH
        #ifdef FABLE_TEST_WITH_ANIMATION_BLEND_STORAGE
        hasData=hasData || combPer!=0;
        for(unsigned side=0;side<2;++side){
            const unsigned* data=reinterpret_cast<const unsigned*>(result+side);
            if(data[2]){
                const C3DAnimationStateBase* state=reinterpret_cast<const C3DAnimationStateBase*>(data[2]);
                const C3DAnimationState& first=state->FindFirstAnimation();
                const C3DAnimationState& dominant=state->FindDominantAnimation();
                firstIndex[side]=first.AnimationIndex;firstTime[side]=first.AnimationTime;
                lastIndex[side]=dominant.AnimationIndex;lastTime[side]=dominant.AnimationTime;
            }
            else assert(!n);
            assert(data[4]-data[3]==20*combPer);
            for(unsigned item=0;item<combPer;++item){
                const C3DAnimationStateAlpha* value=reinterpret_cast<const C3DAnimationStateAlpha*>(data[3])+item;
                combinations[combinationCalls]=value->AnimationIndex;combinationTimes[combinationCalls++]=value->AnimationTime;
            }
        }
#endif
        assert(combinationCalls==2*combPer);
        for(unsigned item=0;item!=combPer;++item){
            unsigned key=expectedCombo[item];unsigned* list=touchLists[key];unsigned* data=nativeData[key];
            if(data[10]){assert(data[6]==i+1 && list[4]==address(data) && list[5]==address(data));
                assert(data[3]==address(list+1) && data[4]==address(list+1));++nativeTouchMoves;}
            else {assert(data[12] && data[6]!=i+1);++nativeQueuedRequests;}
        }
#else
        assert(touches==2*combPer&&combinationCalls==2*combPer);
#endif
        for(k=0;k<combinationCalls;++k){unsigned ix=expectedCombo[k%combPer];assert(combinations[k]==ix&&combinationTimes[k]==expectedAnimationTime(ix,false,k>=combPer));}
#ifndef FABLE_TEST_WITH_ANIMATION_DURATION
        assert(validTimes==2*((n?n+actualT:0)+combPer));
#endif
        for(k=0;k<2;++k){
            assert(slot(k?end:start)==(hasData?result+k:0)&&result[k].count()==(hasData?12u+retainedByLast:11u));
            unsigned oldBase=(old&2)?1:5;assert(previous[k].count()==oldBase-(old&1)&&previous[k].deleted==unsigned(old==3));
            if(n){unsigned first=actualT?32:id;bool second=(n==2 && !actualT);unsigned last=id+second;
                assert(firstIndex[k]==first&&firstTime[k]==expectedAnimationTime(first,false,k));
                assert(lastIndex[k]==last&&lastTime[k]==expectedAnimationTime(last,second,k));}
#ifdef FABLE_TEST_WITH_ANIMATION_BLEND_STORAGE
            unsigned* data=reinterpret_cast<unsigned*>(result+k);
            if(data[2])reinterpret_cast<CIVCountedPointer<C3DAnimationStateBase>*>(data+2)->Reset(0);
            for(unsigned b=0;b<combPer;++b)
                reinterpret_cast<C3DAnimationStateAlpha*>(data[3])[b].~C3DAnimationStateAlpha();
#endif
        }
    }
    
#ifdef FABLE_TEST_WITH_NATIVE_ANIMATION_FILES
    #ifndef FABLE_TEST_WITH_ANIMATION_SERVICE_STORAGE
    assert(pendingPolls>0);printf("%u animation requests inspected with native asynchronous storage\n",pendingPolls);
#endif
    DeleteCriticalSection(nativeBank+0x14c/4);
#endif
#ifdef FABLE_TEST_WITH_ANIMATION_TOUCH
    assert(nativeTouchMoves&&nativeQueuedRequests);
    printf("%u resource moves and %u queued animation requests verified\n",nativeTouchMoves,nativeQueuedRequests);
#endif
    printf("8192 native cache, transition, current/delayed combination, LOD, ownership and morph cases\n0070e2a0_TEST PASS\n");return 0;
}

#endif
