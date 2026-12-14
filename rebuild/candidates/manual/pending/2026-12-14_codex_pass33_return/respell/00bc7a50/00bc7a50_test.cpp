#include <stdio.h>
#include <string.h>
#include "engine/CBaseClassNonCopyable.h"
#define private public
#define protected public
#define FABLE_RETAIL_PASS22_PRIMITIVE_IMPLICIT_DESTRUCTORS
#define FABLE_RETAIL_CENGINESUBPRIMITIVEBASE_PORTABLE_NEW_PASS23
#define FABLE_RETAIL_PROJECT_TEXT_PASS27
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED
#include "engine/CEngineInternalPrimitiveText.h"
#include "engine/CEngineSubPrimitiveText.h"
#undef private
#undef protected

static unsigned starts, finishes, releases, errors;
static union { unsigned long word; unsigned char data[sizeof(CEngineSubPrimitiveText)]; } slot;

inline CBaseClass::CBaseClass() {}
inline CBaseClass::~CBaseClass() {}
inline CBaseClassNonCopyable::CBaseClassNonCopyable() {}
inline CBaseClassNonCopyable::~CBaseClassNonCopyable() {}
inline CWideString::CWideString() : PStringData(0) { ++starts; }
inline CWideString::~CWideString() { ++finishes; }
inline void* __fastcall CEngineSubPrimitiveBase::operator new(unsigned size) {
    if(size!=sizeof slot) ++errors;
    return slot.data;
}
inline void __fastcall CEngineSubPrimitiveBase::operator delete(void* p) {
    if(p!=slot.data) ++errors;
    ++releases;
}

struct Lifecycle : CBaseClassNonCopyable { CWideString text; };
int main() {
    { Lifecycle check; if(check.text.PStringData) return 4; }
    CEngineSubPrimitiveBase::operator delete(slot.data);
    if(starts!=1 || finishes!=1 || releases!=1 || errors) return 5;
    starts=finishes=releases=0;
    unsigned long parent[32][(sizeof(CEngineInternalPrimitiveText)+3)/4];
    for(unsigned i=0;i<4096;++i) {
        memset(slot.data,i&255,sizeof slot);
        CEngineInternalPrimitiveText* in=(i%33==32)?0:reinterpret_cast<CEngineInternalPrimitiveText*>(parent[i%33]);
        CEngineSubPrimitiveText* out=new CEngineSubPrimitiveText(in);
        if(out->Parent!=in || out->NextSubPrimitive || out->Text.PStringData) return 1;
        if(starts!=i+1 || finishes!=i || releases!=i) return 2;
        delete static_cast<CEngineSubPrimitiveBase*>(out);
        if(finishes!=i+1 || releases!=i+1 || errors) return 3;
    }
    puts("00bc7a50_TEST PASS 4096 constructions and virtual deletions");
    return 0;
}
