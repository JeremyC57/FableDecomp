#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <string.h>
#define FABLE_RETAIL_CONTROL_SCHEME_PASS32
#include "engine/CInputTypeMouseButtonEvent.h"
int main(){
    union {unsigned long align;unsigned char bytes[sizeof(CInputTypeMouseButtonEvent)];} storage;
    unsigned char before[sizeof(storage)];
    for(unsigned i=0;i<4096;++i){
        for(unsigned j=0;j<sizeof(storage);++j)storage.bytes[j]=static_cast<unsigned char>(i*19+j*13+(i>>5));
        memcpy(before,storage.bytes,sizeof(storage));
        const CInputTypeMouseButtonEvent* event=reinterpret_cast<const CInputTypeMouseButtonEvent*>(storage.bytes);
        if(event->CInputTypeMouseButtonEvent::GetType()!=NControlSystem::INPUT_TYPE_MOUSE_BUTTON || memcmp(before,storage.bytes,sizeof(storage)))return 1;
    }
    puts("00447a70_TEST PASS 4096 input-type queries");return 0;
}
