#include <stdio.h>
#include <string.h>
class CCreatureActionBase;
class CBrainOutput {
public:
    void SetAsPerformAction(const CCreatureActionBase&);
};
static int calls;
static CCreatureActionBase* __fastcall cloneAction(const CCreatureActionBase*,void*) {
    ++calls;
    return 0;
}
int main() {
    void *slots[12]={0};
    slots[11]=reinterpret_cast<void*>(&cloneAction);
    void **action=slots;
    for (unsigned i=0;i<256;++i) {
        unsigned long output[18]={0};
        output[0]=i;
        reinterpret_cast<CBrainOutput*>(output)->SetAsPerformAction(*reinterpret_cast<const CCreatureActionBase*>(&action));
        if (output[0]!=(i|8) || output[8] || output[9] || calls!=int(i+1)) return 1;
    }
    puts("00860130_TEST PASS");
    return 0;
}
