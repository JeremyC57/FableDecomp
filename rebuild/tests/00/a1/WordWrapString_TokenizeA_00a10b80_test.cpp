#define FABLE_RETAIL_WORDWRAP_PASS32
#include "engine/WordWrap.h"

WordWrap_String::WordWrap_String() : m_pszSource(0),m_iTokens(0),m_pszFirstToken(0) {}
WordWrap_String::WordWrap_String(const char* source) : m_pszSource(source),m_iTokens(0),m_pszFirstToken(0) {}
WordWrap_String::~WordWrap_String() {}

int WordWrap_String::Tokenize(char** destination)
{
    if (!m_pszSource) return 0;
    return TokenizeA(destination);
}
void WordWrap_String::InitTokens(char**& tokens,int count)
{
    if (!tokens) {
        tokens=new char*[count+1];
        tokens[count]=0;
        m_iTokens=count;
    }
}
void WordWrap_String::ClearTokens(char** tokens)
{
    delete[] m_pszFirstToken;
    delete[] tokens;
}
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

unsigned g_uOption,g_uCP;
struct Sample { const char* encoded; unsigned short wide; };
static const Sample ascii[]={{"a",'a'},{"b",'b'},{" ",' '},{"\t",9},{"\r",13},{"(",40},{")",41}};
static const Sample utf8[]={{"a",'a'},{" ",' '},{"\t",9},{"\xe4\xb8\x80",0x4e00},
    {"\xea\xb0\x80",0xac00},{"\xef\xbc\x8c",0xff0c},{"\xe3\x80\x90",0x3010},{"(",40},{")",41}};
static unsigned cases,tokens,written;
static unsigned currentSeed;
static void checked(bool ok,int line) {
    if (!ok) { fprintf(stderr,"line %d seed %u codepage %u flags %u\n",line,currentSeed,g_uCP,g_uOption);exit(1); }
}
#define require(expression) checked(expression,__LINE__)
static bool asian(unsigned short c) {
    return c==0x4e00 || c==0xff0c || c==0x3010 || (c==0xac00 && !(g_uOption&4));
}
static void exercise(const Sample* alphabet,unsigned size,unsigned seed) {
    currentSeed=seed;
    char input[96]={0};unsigned length=seed%10;
    unsigned short codepoints[12]={0};
    unsigned positions[12]={0},boundary[12]={0};
    unsigned random=seed+17;
    for (unsigned i=0;i<length;++i) {
        random=1664525*random+1013904223;
        const Sample& s=alphabet[(random>>12)%size];
        positions[i]=strlen(input);strcat(input,s.encoded);codepoints[i]=s.wide;
    }
    positions[length]=strlen(input);
    unsigned parts=0;
    for (unsigned i=1;i<=length;++i) {
        unsigned short prev=codepoints[i-1],current=codepoints[i];
        bool whitespace=current==32 || current==9 || current==13;
        bool prohibited=(g_uOption&1) && (current==0xff0c || current==41 || prev==0x3010 || prev==40);
        if (!current || (!prohibited && (whitespace || asian(prev) || asian(current))))
            boundary[++parts]=positions[i];
    }
    WordWrap_String text(input);
    require(text.TokenizeA(0)==int(parts)); ++cases;
    char** result=0;
    text.InitTokens(result,parts);
    require(result && !result[parts]);
    char** saved=result;
    text.InitTokens(result,parts+7);require(result==saved);
    for (unsigned run=0;run<2;++run) {
        require(text.TokenizeA(result)==0 && result[parts]==0);
        for (unsigned k=0;k<parts;++k) {
            unsigned bytes=boundary[k+1]-boundary[k];
            require(strlen(result[k])==bytes && !memcmp(result[k],input+boundary[k],bytes));
            if (k) require(result[k]==result[k-1]+strlen(result[k-1])+1);
            ++written;
        }
    }
    text.ClearTokens(result);tokens+=parts;
}
int main() {
    WordWrap_String missing;
    require(missing.Tokenize(0)==0);
    for (unsigned flags=0;flags<4;++flags) {
        g_uOption=(flags&1)|((flags&2)<<1);
        for (unsigned i=0;i<1024;++i) {
            g_uCP=1252;exercise(ascii,sizeof(ascii)/sizeof(*ascii),i);
            g_uCP=65001;exercise(utf8,sizeof(utf8)/sizeof(*utf8),i);
        }
    }
    g_uCP=0xffffffffu;
    WordWrap_String invalid("bad code page");
    require(invalid.Tokenize(0)==0);
    char** slots=0;
    invalid.InitTokens(slots,1);
    char untouched=0;
    slots[0]=&untouched;
    require(invalid.Tokenize(slots)==0 && slots[0]==&untouched && slots[1]==0);
    invalid.ClearTokens(slots);
    require(written==2*tokens);
    printf("%u token arrays, %u tokens, %u byte-for-byte output checks\n",cases,tokens,written);
    puts("00a10b80_TEST PASS");return 0;
}
