#define FABLE_TEST_LINK_SUBJECT
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <new>
#define FABLE_RETAIL_CONTROL_SCHEME_PASS32
#include "engine/CInputTypeMouseButtonEvent.h"

inline NControlSystem::EInputType CInputTypeMouseButtonEvent::GetType() const {std::abort();}
inline bool CInputTypeMouseButtonEvent::operator==(const CInputTypeBase&) const {std::abort();}
inline bool CInputTypeMouseButtonEvent::IsEventOfThisType(const CInputEvent&) const {std::abort();}
inline C2DVector CInputTypeMouseButtonEvent::GetControlDirection(const CInputEvent&) const {std::abort();}
inline bool CInputTypeMouseButtonEvent::IsEventOfThisTypeInQueue(EInputButtonEventType, long, float&) const {std::abort();}
inline bool CInputTypeMouseButtonEvent::IsInputTypeWithButton(EXboxControllerButton) const {std::abort();}
inline bool CInputTypeMouseButtonEvent::IsInputTypeWithMouseButton(EMouseButtonControl) const {std::abort();}
int main(){
    unsigned cases=0;
    for(unsigned i=0;i!=16384;++i){
        union{unsigned long alignment;unsigned char bytes[sizeof(CInputTypeMouseButtonEvent)+8];} slot;
        memset(slot.bytes,int(i&255),sizeof(slot.bytes));
        EMouseButtonControl button=static_cast<EMouseButtonControl>((i*19)%32);
        C2DVector direction(float(int(i%137)-66)*0.5f,float(int(i%229)-103)*0.25f);
        CInputTypeMouseButtonEvent* result=new(slot.bytes) CInputTypeMouseButtonEvent(button,direction);
        union{unsigned long alignment;unsigned char bytes[sizeof(CInputTypeMouseButtonEvent)];} duplicate;
        CInputTypeMouseButtonEvent* copy=new(duplicate.bytes) CInputTypeMouseButtonEvent(*result);
        if(*reinterpret_cast<void**>(copy)!=*reinterpret_cast<void**>(result))return 4;
        if(result!=reinterpret_cast<CInputTypeMouseButtonEvent*>(slot.bytes) || !*reinterpret_cast<void**>(slot.bytes))return 1;
        if(memcmp(slot.bytes+4,&button,4) || memcmp(slot.bytes+8,&direction,sizeof(direction)))return 2;
        for(unsigned j=sizeof(*result);j<sizeof(slot.bytes);++j)if(slot.bytes[j]!=(i&255))return 3;
        ++cases;
    }
    printf("00447a40_TEST PASS %u constructor calls\n",cases);return 0;
}
