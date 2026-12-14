#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <string.h>
class C3DAnimationBlendState {public: void SetInterpolate(const C3DAnimationBlendState&,const C3DAnimationBlendState&,float);};
class CAnimateThing {
public:
    void GetPMeshAnims(C3DAnimationBlendState**,C3DAnimationBlendState**)const;
    void GetInterpolatedMeshAnim(C3DAnimationBlendState&,float)const;
    void check()const{UpdateCachedAnims();}
    void checkCalc()const{CalcCachedAnims();}
private:
    void UpdateCachedAnims()const;
    void CalcCachedAnims()const;
};
static unsigned calls;static const CAnimateThing* subject;
namespace NGlobalConsole {bool EnableAnimationLoadingStallReductionTechnique;}
class CMainGameComponent {protected:static CMainGameComponent* PMainGameComponent;};
static unsigned game[12],world[24],bank[8],anim[0xbc/4],shared[4][9];static bool loaded[4];
CMainGameComponent* CMainGameComponent::PMainGameComponent=reinterpret_cast<CMainGameComponent*>(game);
class C3DAnimationInfo {public:bool IsLoaded()const;};
class CMeshDataBank {public:const C3DAnimationInfo* PeekAnimation(unsigned long)const;};
inline bool C3DAnimationInfo::IsLoaded()const{return *reinterpret_cast<const bool*>(this);}
inline const C3DAnimationInfo* CMeshDataBank::PeekAnimation(unsigned long v)const {
    return reinterpret_cast<const C3DAnimationInfo*>(loaded+(v%4));
}
inline void CAnimateThing::CalcCachedAnims()const {if(this==subject)++calls;}
class State {public:
    virtual ~State(){} virtual void slot1(){} virtual int type()const{return kind;}
    unsigned refs,index;float time;int kind;
};
int main(){
    State state[4];subject=reinterpret_cast<CAnimateThing*>(anim);
    game[0x24/4]=reinterpret_cast<unsigned>(world);world[0x3c/4]=reinterpret_cast<unsigned>(bank);
    subject->checkCalc();C3DAnimationInfo const* warm=reinterpret_cast<const CMeshDataBank*>(bank)->PeekAnimation(0);warm->IsLoaded();
    for(unsigned trial=0;trial<16384;++trial){
        memset(anim,0,sizeof(anim));memset(shared,0,sizeof(shared));calls=0;
        unsigned stamp=trial^0x371f,u=trial%16,v=(trial/16)%16;
        bool validate=(trial&0x100)!=0,stale=(trial&0x200)!=0;
        NGlobalConsole::EnableAnimationLoadingStallReductionTechnique=validate;
        anim[0x98/4]=stamp;anim[0x9c/4]=stamp+stale;
        unsigned expected[4],counts[4]={11,11,11,11};bool valid[4];
        for(unsigned i=0;i<4;++i){
            loaded[i]=((u>>i)&1)!=0;valid[i]=loaded[i] && ((v>>i)&1)!=0;
            state[i].refs=1;state[i].index=i;state[i].kind=(trial+i)%2;
            shared[i][1]=11;shared[i][2]=reinterpret_cast<unsigned>(state+i);
            expected[i]=(v>>i&1)?reinterpret_cast<unsigned>(shared[i]):0;
            anim[0x6c/4+2*i]=expected[i];
        }
        if(stale){
            int src=-1,dst=-1;
            if(!validate||(valid[0]&&valid[1])){src=0;dst=2;}
            else if(valid[2]&&valid[3]){src=2;dst=0;}
            if(src>=0)for(i=0;i<2;++i){
                if(expected[dst+i])--counts[dst+i];if(expected[src+i])++counts[src+i];expected[dst+i]=expected[src+i];
            }
        }
        subject->check();if(calls!=unsigned(stale)||anim[0x9c/4]!=stamp)return 1;
        for(i=0;i<4;++i)if(shared[i][1]!=counts[i]||anim[0x6c/4+2*i]!=expected[i])return 2;
    }
    puts("0070e520_TEST PASS 16384 refresh stamps, validity masks, last-state restoration and refcount cases");return 0;
}
