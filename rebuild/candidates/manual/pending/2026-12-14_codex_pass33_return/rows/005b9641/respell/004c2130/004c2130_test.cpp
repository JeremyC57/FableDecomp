#define FABLE_TEST_LINK_SUBJECT
#include <cassert>
#include <cstdio>
#include <new>
class C3DOrientationInterpolator {
public:virtual ~C3DOrientationInterpolator();float axes[12];
};
namespace std {template<class T,class V>void __cdecl _Construct(T*,const V&);}
int main(){
    for(unsigned i=0;i<8192;++i){
        unsigned input[13],out[13];
        for(unsigned j=0;j<13;++j){input[j]=i*31+j;out[j]=0;}
        C3DOrientationInterpolator* dst=reinterpret_cast<C3DOrientationInterpolator*>(out);
        std::_Construct(dst,*reinterpret_cast<const C3DOrientationInterpolator*>(input));
        assert(out[0] && out[0]!=input[0]);
        for(unsigned j=1;j<13;++j)assert(input[j]==out[j]);
        typedef void* (__fastcall *Slot)(void*,void*,unsigned);
        Slot destroy=*reinterpret_cast<Slot*>(out[0]);
        if(i&1){
            void* mem=::operator new(sizeof(out));
            C3DOrientationInterpolator* obj=static_cast<C3DOrientationInterpolator*>(mem);
            std::_Construct(obj,*dst);
            assert(destroy(obj,0,1)==mem);
        }
        assert(destroy(dst,0,0)==dst);
    }
    puts("004c2130_TEST PASS 8192 native orientation copies and deleting slots");
}
