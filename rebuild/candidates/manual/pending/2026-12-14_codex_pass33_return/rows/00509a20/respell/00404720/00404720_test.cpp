#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSTRINGPARSER
#define FABLE_RETAIL_CPARSEDITEM
#define FABLE_RETAIL_STLP_LIST
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "engine/CStringParser.h"
const char CCharString::NullChar=0;
struct TextStorage {const char* data;unsigned long size;};
static TextStorage stores[3];static unsigned token,assigned,calls,baseConstructed;
inline CBaseClass::CBaseClass() {++baseConstructed;}
inline CBaseClass::~CBaseClass(){}
inline CCharString::CCharString() {PStringData=0;}
inline CCharString::CCharString(const char* text,long) {
    if(!*text){PStringData=0;return;}
    TextStorage& store=stores[token++%3];store.data=text;store.size=strlen(text);
    PStringData=reinterpret_cast<CCharStringData*>(&store);
}
inline CCharString::~CCharString() {}
inline const CCharString& CCharString::operator=(const CCharString& src) {
    ++assigned;PStringData=src.PStringData;return *this;
}
static const CCharString* expectedText;static const CCharString* expectedFile;
static long expectedOffset;
static void __fastcall onError(const CCharString&){}
typedef void (__fastcall* Callback)(const CCharString&);static Callback expectedCallback;
inline void CStringParser::Init(const char* text,Callback callback,const CCharString& file,long offset) {
    ++calls;
    if(text && strcmp(text,expectedText->GetAsCharArray())!=0)abort();
    if(!text || strcmp(file.GetAsCharArray(),expectedFile->GetAsCharArray()) ||
       callback!=expectedCallback || offset!=expectedOffset || !Comments.empty() ||
       strcmp(TempCharString.GetAsCharArray(),text))abort();
    String=text;Filename=file;ErrorCallback=callback;BaseLineOffset=offset;
}
struct ObservedParser:public CStringParser {
    ObservedParser(const CCharString& text,Callback cb,const CCharString& file,long ofs)
    :CStringParser(text,cb,file,ofs){}
    bool ok()const {return !strcmp(String,expectedText->GetAsCharArray())&&
      !strcmp(Filename.GetAsCharArray(),expectedFile->GetAsCharArray())&&ErrorCallback==expectedCallback&&
      BaseLineOffset==expectedOffset&&Comments.empty();}
};
int main(){
    CCharString empty,seed("setup",-1);empty=seed; CBaseClass base;
    for(unsigned i=0;i<8192;++i){
        CCharString text(i&1?"NAVIGATION_TRANSITION_POINT_3_2":"",-1);
        CCharString file(i&2?"levels/map.txt":"",-1);
        expectedText=&text;expectedFile=&file;expectedCallback=(i&4)?onError:0;expectedOffset=long(i)*17-34010;
        calls=assigned=baseConstructed=0;
        ObservedParser parser(text,expectedCallback,file,expectedOffset);
        if(calls!=1||assigned!=2||baseConstructed!=1||!parser.ok())return 1;
        parser.Init(text.GetAsCharArray(),expectedCallback,file,expectedOffset);
        if(calls!=2||!parser.ok())return 2;
    }
    puts("00404720_TEST PASS 8192 original parser constructions, owned strings, callbacks, sentinel and signed offsets");
}
