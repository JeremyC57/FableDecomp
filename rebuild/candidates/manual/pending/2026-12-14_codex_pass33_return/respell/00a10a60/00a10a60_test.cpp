#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_WORDWRAP_PASS32
#include "engine/WordWrap.h"
#include <stdio.h>
#include <stdlib.h>
typedef WordWrapCharacter Unit;
unsigned g_uOption=0;
WordWrap_String::WordWrap_String(const char* text) : m_pszSource(text),m_iTokens(0),m_pszFirstToken(0) {}
WordWrap_String::~WordWrap_String() { operator delete(m_pszFirstToken); }
static unsigned readUnit(const unsigned char* p)
{
    return p[0]+256u*p[1];
}
static bool east(unsigned c)
{
    return (c>=0x1100 && c<=0x11ff) || (c>=0x3000 && c<=0xd7af)
        || (c>=0xf900 && c<=0xfaff) || (c>=0xff00 && c<=0xffdc);
}
int main()
{
    // Use byte offsets in the oracle. The shipped cursor starts at +1 byte.
    const Unit alphabet[]={0x41,0x30,0x4e00,0x4100,0x2000,0x0900,0x0d00,0x01,0xff};
    for (unsigned trial=0;trial<4096;++trial) {
        Unit data[17]={0};
        Unit* text=data+1;
        int n=trial%13;
        unsigned random=trial+17;
        for (int i=0;i<n;++i) {
            random=random*1664525+1013904223;
            text[i]=alphabet[(random>>16)%9];
        }
        const unsigned char* raw=reinterpret_cast<const unsigned char*>(text);
        int ends[16]={0}, count=0;
        for (int offset=1;offset<2*n;offset+=2) {
            unsigned c=readUnit(raw+offset);
            if (c==0 || c==9 || c==13 || c==32 || east(c) || east(readUnit(raw+offset-2)))
                ends[++count]=offset;
        }
        WordWrap_String string(reinterpret_cast<const char*>(text));
        if (string.TokenizeW(0)!=count) return 1;
        // Supply the count as InitTokens does when creating the output array.
        char** tokens=0;
        string.InitTokens(tokens,count);
        Unit** out=reinterpret_cast<Unit**>(tokens);
        for (int pass=0;pass<2;++pass) {
            if (string.TokenizeW(out) || out[count]) return 2;
            for (int j=0;j<count;++j) {
                int length=(ends[j+1]-ends[j])/2;
                if (!out[j] || out[j][length]) return 3;
                bool truncated=false;
                for (int k=0;k<length;++k) {
                    unsigned c=readUnit(raw+ends[j]+2*k);
                    if (!c) truncated=true;
                    if (out[j][k]!=(truncated ? 0 : c)) return 4;
                }
            }
        }
        delete[] tokens;
    }
    puts("00a10a60_TEST PASS 4096");
    return 0;
}
void WordWrap_String::InitTokens(char**& tokens,int count)
{
    m_iTokens=count;
    tokens=new char*[count+1];
    tokens[count]=0;
}
