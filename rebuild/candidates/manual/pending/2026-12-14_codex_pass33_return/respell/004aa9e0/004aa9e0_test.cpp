#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <new>
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CSCRIPTTHING_PROTECTED_NULLSTRING_PASS32
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"

namespace {
static unsigned live, calls;
static CCharString* empty;
static CCharString* label;
union HandleImage { double align; unsigned char bytes[sizeof(CScriptThing)]; } handle;
void* slots[79];
struct Actor { void** table; } actor={slots};
static unsigned& tag(CCharString& s) { return *reinterpret_cast<unsigned*>(&s); }
}
inline CCharString::CCharString():PStringData(0) {
    if(!empty) empty=this;
    ++live;
}
inline CCharString::CCharString(const CCharString& other):PStringData(other.PStringData) { ++live; }
inline CCharString::~CCharString() { assert(live); --live; }
CCharString CScriptThing::NullString;

static CCharString* FABLE_FASTCALL fetch(Actor* self,void*,CCharString* result) {
    assert(self==&actor);
    ++calls;
    return new(result) CCharString(*label);
}
int main() {
    CScriptThing* thing=reinterpret_cast<CScriptThing*>(handle.bytes);
    slots[8]=(void*)fetch;
    assert(empty && live==1);
    {
        CCharString text;
        label=&text;
        for(unsigned i=0;i<8192;++i) {
            tag(text)=i+100;
            bool present=(i%2)!=0;
            thing->PImp.Data=present ? reinterpret_cast<CScriptThing*>(&actor) : 0;
            calls=0;
            {
                CCharString result=thing->CScriptThing::GetCurrentMapName();
                assert(tag(result)==(present ? tag(text) : 0));
            }
            assert(live==2 && calls==(present ? 1U : 0U));
        }
    }
    assert(live==1);
    puts("004aa9e0_TEST PASS 8192 null and dispatch paths");
    return 0;
}
