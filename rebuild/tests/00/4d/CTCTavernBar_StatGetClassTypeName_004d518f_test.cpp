// Standalone original-object ABI test. Unexercised game virtuals are fatal
// tripwires. Only the indicated production member is defined by the row.
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
static int bad, calls;
#define CHECK(v) do { if (!(v)) { ++bad; printf("failure line %d\n",__LINE__); } } while(0)
struct Text { const char* text; };
struct Object { unsigned long words[16]; };
static Object owner;
extern "C" void __cdecl Unexpected() { abort(); }
#pragma comment(linker,"/alternatename:@StaticName@4=?StatGetClassTypeName@CTCTavernBar@@SI?AVCCharString@@XZ")
extern "C" Text* __fastcall StaticName(Text*);
#pragma comment(linker,"/alternatename:??0CCharString@@QAE@PBDJ@Z=@MakeText@16")

extern "C" void* __fastcall NewBar(Object* bar,void*,Object* parent) {
    CHECK(parent==&owner);++calls;bar->words[0]=0xfedcu;return bar;
}
extern "C" Text* __fastcall MakeText(Text* out,void*,const char* text,long count) {
    CHECK(count==-1); CHECK(strcmp(text,"CTCTavernBar")==0); ++calls; out->text=text; return out;
}
extern "C" Object* __fastcall InitBase(Object* self,void*,Object* parent) {
    CHECK(parent==&owner); ++calls; self->words[0]=0;self->words[1]=(unsigned long)parent;self->words[2]=0;return self;
}
extern "C" void* __fastcall InitPointer(unsigned long* ptr,void*) {
    ++calls;ptr[0]=0;ptr[1]=0;return ptr;
}
int main()
{
    Text s; s.text=0; CHECK(StaticName(&s)==&s); CHECK(s.text && !strcmp(s.text,"CTCTavernBar") && calls==1);
    if(bad) return 1; puts("GETACTIONNAME_004d518f_OK; 004d518f_TEST PASS original production interface and boundary state");
    return 0;
}
