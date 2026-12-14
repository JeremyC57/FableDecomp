#define FABLE_RETAIL_LOOK_HEAD_ANIM
#define FABLE_RETAIL_TALK_UPDATE_PASS29
#define FABLE_RETAIL_CANIMATETHING_ISANIMATIONFINISHED
#define FABLE_RETAIL_CANIMATETHING_MAINANIM
#define FABLE_RETAIL_CANIMATETHING_REMOVE_COMBINATION_CALL_PASS24
#define FABLE_RETAIL_CANIMATETHING_TYPE_FLAGS_PASS33
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_GAMESCRIPTINTERFACE
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CREATURE_EXPRESSION_PASS33
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_STLP_LIST
#include "fable_string.h"
#include "engine/CTCCreatureExpression.h"
#include "engine/CAnimInit.h"
#include "engine/CAnimateThing.h"
#include "engine/CWorld.h"
#include "engine/CGameScriptInterface.h"

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

template<class T> union Image {
    double align;
    unsigned char raw[sizeof(T)];
    T& ref() {return *reinterpret_cast<T*>(raw);}
};
static Image<CWorld> world;
static Image<CGameScriptInterface> script;
static Image<CAnimateThing> animator;
static Image<CTCCreatureExpression> subject;
static bool movie;
static int errors, queries, adds, removals, resets, blinks, movies, creates;
static bool exists[4];
static int clips[4];
static float prevWeight[4],nextWeight[4];
static bool keep[4];
static void check(bool b) { if(!b) ++errors; }
struct MovieProbe {
    bool active() const { ++movies;return movie; }
};
inline CWorld& CTCBase::GetWorld() const {return world.ref();}
inline void CTCCreatureExpression::UpdateBlinking(CAnimateThing& a,const CAnimateThingUpdate&) {
    check(&a==&animator.ref() && !queries);
    ++blinks;
}
#ifndef TEST_REAL_STATE
inline void CTCCreatureExpression::CExpressionState::Update(float dt) {
    check(dt==0.125f && blinks==1 && !queries);
    OldWeight=Weight;
    Weight=nextWeight[AnimIndex];
}
#endif
inline CAnimSet* CAnimateThing::GetCombinationAnimFromTypeAndIndex(long type,long index) {
    check(type==18 && index==queries && blinks==1);
    ++queries;
    return exists[index]?reinterpret_cast<CAnimSet*>(clips+index):0;
}
inline void CAnimateThing::RemoveCombinationAnim(const CAnimSet* anim) {
    int i=queries-1;
    check(!keep[i] && anim==(exists[i]?reinterpret_cast<CAnimSet*>(clips+i):0));
    ++removals;
}
inline void CAnimateThing::RemoveAllAnimsWithTypeFlags(unsigned long flags) {
    check(flags==1 && !movies);
    ++resets;
}
inline void CAnimInit::Init(unsigned char type,unsigned long flags,long index,EAnimUpdateMode mode,
                            bool loop,unsigned long options,long priority) {
    check(type==18 && flags==1 && mode==ANIM_UPDATE_NONE && !loop && !options && priority==100);
    Anim=index;
    ++creates;
}
inline void CAnimateThing::AddCombinationAnim(const CAnimInit& init,long a,long b,bool x,bool y) {
    check(!movie && movies==1 && resets==1 && !a && !b && !x && !y);
    int i=init.Anim;
    check(keep[i] && init.Alpha==nextWeight[i] && init.LastAlpha==prevWeight[i]);
    check(init.Frame.Current==1.0f && init.Frame.Last==1.0f);
    ++adds;
}
struct Probe : CTCCreatureExpression {
    typedef std::_List_node<CExpressionState> Node;
    template<class T> static void require(T ptr){check(ptr!=0);}
    static int exercise() {
        require(&Probe::UpdateBlinking);
        require(&Probe::GetWorld);
        require(&CExpressionState::Update);
        require(&CAnimateThing::GetCombinationAnimFromTypeAndIndex);
        require(&CAnimateThing::RemoveCombinationAnim);
        require(&CAnimateThing::RemoveAllAnimsWithTypeFlags);
        require(&CAnimateThing::AddCombinationAnim);
        require(&CAnimInit::Init);
        void* table[396]={0};
        void** vt=table;
        bool (MovieProbe::*fn)() const=&MovieProbe::active;
        memcpy(table+395,&fn,4);
        memcpy(script.raw,&vt,4);
        CGameScriptInterface* game=&script.ref();
        memcpy(world.raw+0x38,&game,4);
        CAnimateThingUpdate update;
        update.TimePassed=0.125f;
        for(unsigned n=0;n<8192;++n) {
            std::_List_node_base head;
            std::_List_node_base* p=&head;
            head._M_next=head._M_prev=p;
            memcpy(subject.raw+12,&p,4);
            movie=(n&4096)!=0;
            queries=adds=removals=resets=blinks=movies=creates=0;
            int count=(n&4095)?4:0;
            int remaining=0;
            int i;
            for(i=0;i<count;++i) {
                Node* node=(Node*)calloc(1,sizeof(Node));
                node->_M_prev=head._M_prev;
                node->_M_next=p;
                head._M_prev->_M_next=node;
                head._M_prev=node;
                unsigned bits=n>>(3*i);
                CExpressionState& state=node->_M_data;
                state.AnimIndex=i;
                state.MaxWeight=1.0f;
                state.Primary=(bits&1)!=0;
                exists[i]=(bits&2)!=0;
                float w=(bits&4)?(i+1)*0.25f:0.0f;
                prevWeight[i]=state.Weight=w;
                float next=state.Primary?w+0.375f:w-0.375f;
                nextWeight[i]=next<0?0:(next>1?1:next);
                keep[i]=state.Primary || (exists[i] && w!=0);
                if(keep[i]) ++remaining;
            }
            subject.ref().Update(animator.ref(),update);
            check(blinks==1 && queries==count && removals==count-remaining);
            check(resets==int(remaining!=0) && movies==resets);
            check(adds==(movie?0:remaining) && creates==adds);
            std::_List_node_base* node=head._M_next;
            for(i=0;i<count;++i) if(keep[i]) {
                if(node==p) return 2;
                CExpressionState& state=static_cast<Node*>(node)->_M_data;
                check(state.AnimIndex==i && state.Weight==nextWeight[i] && state.OldWeight==prevWeight[i]);
                check(node->_M_next->_M_prev==node);
                std::_List_node_base* next=node->_M_next;
                free(node);
                node=next;
            }
            check(node==p);
        }
        if(errors) {printf("%d errors\n",errors);return 1;}
        puts("00729200_TEST PASS 8192 state lists");
        return 0;
    }
};
int main() {return Probe::exercise();}
