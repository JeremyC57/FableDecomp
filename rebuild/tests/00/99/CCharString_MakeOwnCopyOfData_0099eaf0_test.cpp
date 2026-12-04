#define FABLE_RETAIL_STLP_FILL_CHAR
#define FABLE_RETAIL_CCHARSTRING_PLUS_EQUALS_INLINE
#define FABLE_RETAIL_CCHARSTRING_APPEND_TEXT
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CCHARSTRING_FORMAT_PASS29
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_SPRINTF
#define FABLE_RETAIL_CCHARSTRING_APPEND_CHAR
#define FABLE_RETAIL_CCHARSTRINGDATA_FRIEND
#define FABLE_RETAIL_SHOVE_STRING_CLEANUP_PASS23
#define FABLE_RETAIL_CCHARSTRING_CONCAT_STRING
#include "fable_string.h"


#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#pragma pack(push,1)
struct BufferLayout { char* text; unsigned long length; unsigned long capacity; unsigned char flags; };
struct DataLayout { BufferLayout text; long refs; };
#pragma pack(pop)
static int failures;
static int unexpected_append;
const char CCharString::NullChar=0;

// The separately emitted public CCharString::operator+= refers to this
// buffer primitive. Neither protected operation under test may call it.
template<> void CBasicString<char>::Append(const char*,unsigned long)
{
    ++unexpected_append;
}

#define CHECK(x) do { if(!(x)) { ++failures; printf("failed line %d\n", __LINE__); } } while(0)
static unsigned calls;
static const char* incoming;
static unsigned long received;
static void fill(BufferLayout* storage,const char* source,unsigned long n) {
    ++calls;incoming=source;received=n;
    storage->text=new char[n+1];memcpy(storage->text,source,n);storage->text[n]=0;
    storage->length=n;storage->capacity=n+1;storage->flags=1;
}
#pragma comment(linker,"/alternatename:??0?$CBasicString@D@@QAE@PBD@Z=@CopyText@12")
#pragma comment(linker,"/alternatename:?SetString@?$CBasicString@D@@IAEXPBDK@Z=@CopyCount@16")
extern "C" void* __fastcall CopyText(BufferLayout* p,void*,const char* source) { fill(p,source,strlen(source)); return p; }
extern "C" void __fastcall CopyCount(BufferLayout* p,void*,const char* source,unsigned long n) { fill(p,source,n); }
#pragma comment(linker,"/alternatename:@MakePrivate@8=?MakeOwnCopyOfData@CCharString@@IAEXXZ")
extern "C" void __fastcall MakePrivate(DataLayout**,void*);
int main() {
    DataLayout* handle=0;MakePrivate(&handle,0);CHECK(!handle && !calls);
    DataLayout initial;fill(&initial.text,"lookup",6);initial.refs=1;handle=&initial;calls=0;
    MakePrivate(&handle,0);CHECK(handle==&initial && !calls && initial.refs==1);
    initial.refs=3;MakePrivate(&handle,0);
    CHECK(calls==1 && handle!=&initial && handle->refs==1 && initial.refs==2);
    CHECK(handle->text.text!=initial.text.text && !strcmp(handle->text.text,"lookup"));
    handle->text.text[0]='L';CHECK(initial.text.text[0]=='l');
    delete[] handle->text.text;::operator delete(handle);delete[] initial.text.text;
    if(failures || unexpected_append)return 1;puts("0099eaf0_TEST PASS");return 0;
}
