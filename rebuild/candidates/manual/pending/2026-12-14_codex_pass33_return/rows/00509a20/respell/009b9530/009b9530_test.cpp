#define FABLE_TEST_LINK_SUBJECT
#include <cassert>
#include <cstdio>
#include <cstring>
class CCharString {public:const char* text;const CCharString& operator=(const CCharString&);};
class CStringParser {public:
    unsigned signature;const char* string;unsigned baseLine;CCharString filename,temp;void* comments;
    void (__fastcall* callback)(const CCharString&);bool quoted;unsigned char pad[3];unsigned position,line;
    void Init(const char*,void (__fastcall*)(const CCharString&),const CCharString&,long);
};
static unsigned assigns;
inline const CCharString& CCharString::operator=(const CCharString& rhs){text=rhs.text;++assigns;return *this;}
static void __fastcall onError(const CCharString&){}
int main(){
    CCharString a,b;a.text="a";b=a;assert(b.text==a.text);
    for(unsigned i=0;i<8192;++i){
        CStringParser p;memset(&p,0x7a,sizeof(p));CCharString name;name.text=i&1?"map.world":"";
        const char* text=i&2?"NewMap":"EndMap";long line=long(i*31)-66000;void (__fastcall* cb)(const CCharString&)=i&4?onError:0;
        p.Init(text,cb,name,line);assert(p.string==text && p.baseLine==(unsigned)line && p.position==0 && p.line==(unsigned)line && !p.quoted && p.callback==cb && p.filename.text==name.text);
        assert(p.signature==0x7a7a7a7a && (unsigned)p.temp.text==0x7a7a7a7a && (unsigned)p.comments==0x7a7a7a7a && p.pad[0]==0x7a && p.pad[1]==0x7a && p.pad[2]==0x7a);
    }
    assert(assigns==8193);puts("009b9530_TEST PASS 8192 parser initializations, callbacks and preserved state");
}
