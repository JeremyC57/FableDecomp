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
inline void CAnimateThing::UpdateCachedAnims()const {if(this==subject)++calls;}
static const C3DAnimationBlendState *outStart,*outEnd,*receptor;static float weight;
inline void C3DAnimationBlendState::SetInterpolate(const C3DAnimationBlendState& a,const C3DAnimationBlendState& b,float t){
    outStart=&a;outEnd=&b;weight=t;receptor=this;
}
int main(){unsigned raw[0xbc/4];subject=reinterpret_cast<const CAnimateThing*>(raw);
    subject->check();if(calls!=1)return 1;
    for(unsigned i=0;i<8192;++i){unsigned before=calls;C3DAnimationBlendState local,*first=0,*last=0;
    float t=float(int(i)-4096)/128.0f;local.SetInterpolate(local,local,t);receptor=0;subject->GetInterpolatedMeshAnim(local,t);if(receptor!=&local||weight!=t||reinterpret_cast<const unsigned*>(outStart)!=raw+0x68/4||reinterpret_cast<const unsigned*>(outEnd)!=raw+0x70/4)return 3;
        if(calls!=before+1)return 2;
    }
    puts("0070e650_TEST PASS 8192 original cached animation forwarding cases");return 0;
}
