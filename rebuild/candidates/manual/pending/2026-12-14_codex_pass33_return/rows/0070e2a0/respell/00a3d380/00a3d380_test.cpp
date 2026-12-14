#define FABLE_TEST_LINK_SUBJECT
#include <stdlib.h>
#include <new>
#include <stdio.h>
class CIVCountedPointeeBase {public:virtual ~CIVCountedPointeeBase(){} virtual void Delete()const{} unsigned refs;};
class C3DAnimationState;
class C3DAnimationStateBase:public CIVCountedPointeeBase {
public:enum EType{state,alpha,transition};virtual EType GetType()const=0;
virtual const C3DAnimationState& FindFirstAnimation()const=0;
virtual const C3DAnimationState& FindDominantAnimation()const=0;
virtual void Validate()=0;
};
class C3DAnimationState:public C3DAnimationStateBase {
public:virtual EType GetType()const{return state;}virtual const C3DAnimationState& FindFirstAnimation()const{return *this;}
virtual const C3DAnimationState& FindDominantAnimation()const{return *this;}virtual void Validate(){}
unsigned index;float time;
};
class C3DAnimationStateAlpha:public C3DAnimationState {
public:virtual EType GetType()const{return alpha;}virtual void Validate(){}float weight;
};
namespace std {
template<class T> class allocator{};struct __false_type{};
template<class T,class A=allocator<T> > class vector {
public:T* start;T* finish;T* end;void push_back(const T&);
void insertRange(unsigned index,const T& item,unsigned count){_M_insert_overflow(start+index,item,__false_type(),count,index==unsigned(finish-start));}
protected:void _M_insert_overflow(T*,const T&,const __false_type&,unsigned,bool);
};
}
int main(){
    C3DAnimationState state;C3DAnimationStateAlpha source;CIVCountedPointeeBase counted;
    if(state.GetType()!=state.state || source.GetType()!=state.alpha)return 1;
    unsigned growths=0,multiple=0;
    for(unsigned i=0;i<8192;++i){
        unsigned count=i%9,capacity=count+((i>>1)&1);C3DAnimationStateAlpha* memory=capacity?static_cast<C3DAnimationStateAlpha*>(malloc(capacity*sizeof(source))):0;
        std::vector<C3DAnimationStateAlpha> v;v.start=memory;v.finish=memory+count;v.end=memory+capacity;
        for(unsigned k=0;k<count;++k){C3DAnimationStateAlpha* item=new(memory+k) C3DAnimationStateAlpha;item->index=k;item->refs=i+1;item->time=float(k);item->weight=.5f;}
        source.refs=i+2;source.index=400+i;source.time=float(i);source.weight=.25f;
        unsigned prefix=count,added=1;
        if(i&1){prefix=count?((i/3)%(count+1)):0;added=1+i%4;v.insertRange(prefix,source,added);++growths;if(added>1)++multiple;}
        else{v.push_back(source);if(capacity==count)++growths;}
        if(unsigned(v.finish-v.start)!=count+added||v.end<v.finish)return 2;
        for(k=0;k<count+added;++k){
            bool fresh=k>=prefix&&k<prefix+added;unsigned expected=fresh?source.index:k-(k>=prefix+added?added:0);
            C3DAnimationStateAlpha& value=v.start[k];
            if(value.index!=expected||value.time!=(fresh?source.time:float(expected))||value.refs!=(fresh?source.refs:i+1)||
               value.weight!=(fresh?.25f:.5f)||value.GetType()!=state.alpha)return 3;
        }
        for(k=0;k<count+added;++k)v.start[k].~C3DAnimationStateAlpha();
        free(v.start);
    }
    printf("00a3d380_TEST PASS 8192 genuine alpha insertions, %u reallocations and %u multiple fills\n",growths,multiple);return 0;
}
