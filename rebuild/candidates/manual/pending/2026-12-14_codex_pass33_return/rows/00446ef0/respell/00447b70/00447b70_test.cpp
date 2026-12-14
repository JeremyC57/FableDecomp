#define FABLE_TEST_LINK_SUBJECT
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <new>
#define FABLE_RETAIL_CONTROL_SCHEME_PASS32
#include "engine/CInputTypeMouseWheelMovementUpEvent.h"

static void* watched;
static unsigned frees;
static void* postVtable;
void operator delete(void* memory) {
    if(memory==watched){++frees;postVtable=*static_cast<void**>(memory);}
    std::free(memory);
}
inline NControlSystem::EInputType CInputTypeMouseWheelMovementUpEvent::GetType() const {std::abort();}
inline bool CInputTypeMouseWheelMovementUpEvent::operator==(const CInputTypeBase&) const {std::abort();}
inline bool CInputTypeMouseWheelMovementUpEvent::IsEventOfThisType(const CInputEvent&) const {std::abort();}
inline C2DVector CInputTypeMouseWheelMovementUpEvent::GetControlDirection(const CInputEvent&) const {std::abort();}
inline bool CInputTypeMouseWheelMovementUpEvent::IsEventOfThisTypeInQueue(EInputButtonEventType, long, float&) const {std::abort();}
inline bool CInputTypeMouseWheelMovementUpEvent::IsInputTypeWithButton(EXboxControllerButton) const {std::abort();}
inline bool CInputTypeMouseWheelMovementUpEvent::IsInputTypeWithMouseButton(EMouseButtonControl) const {std::abort();}
typedef void* (__fastcall* ScalarDestructor)(void*,void*,unsigned);
int main() {
    unsigned cases=0;
    for(unsigned i=0;i<8192;++i) {
        void* memory=std::malloc(sizeof(CInputTypeMouseWheelMovementUpEvent)+8);
        std::memset(memory,int(i&255),sizeof(CInputTypeMouseWheelMovementUpEvent)+8);
        CInputTypeMouseWheelMovementUpEvent* object=new(memory) CInputTypeMouseWheelMovementUpEvent();
        void** original=*reinterpret_cast<void***>(object);
        ScalarDestructor destroy=reinterpret_cast<ScalarDestructor>(original[0]);
        watched=object;frees=0;postVtable=0;
        if(destroy(object,0,i)!=memory || frees!=(i&1))return 1;
        if(i&1){if(!postVtable || postVtable==original)return 2;}
        else {
            void** base=*reinterpret_cast<void***>(object);
            if(!base || base==original)return 3;
            for(unsigned j=1;j<8;++j)if(base[j]!=base[1])return 4;
            unsigned char* end=reinterpret_cast<unsigned char*>(object)+sizeof(CInputTypeMouseWheelMovementUpEvent);
            for(unsigned j=0;j<8;++j)if(end[j]!=(i&255))return 5;
            std::free(memory);
        }
        watched=0;++cases;
    }
    std::printf("00447b70_TEST PASS %u virtual deleting-destructor calls\n",cases);return 0;
}
