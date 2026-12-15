#include "rebuild_abi.h"
#include <stdio.h>
#include <stdlib.h>
#define FABLE_RETAIL_WORDWRAP_PASS32
#define FABLE_RETAIL_WORDWRAP_ENTRY_NATIVE_PASS33
#include "engine/WordWrap.h"

#ifndef FABLE_TEST_WITH_WORDWRAP
const FableWordWrapWideChar* FABLE_FASTCALL WordWrap_FindNonWhiteSpaceForward(const FableWordWrapWideChar* p)   // 0x00A10310 stand-in
{
    while (*p == 9 || *p == 13 || *p == 32 || *p == 0x3000)
        ++p;
    if (*p == 10)
        ++p;
    return *p ? p : 0;
}

#endif
unsigned g_uOption;
unsigned (FABLE_FASTCALL *GetWidthW)(FableWordWrapWideChar);
static const FableWordWrapWideChar* input;
static unsigned measured,expectedReads,cases,kind;
static unsigned advance(FableWordWrapWideChar c) {
    if (kind==0) return 1;
    if (kind==1) return c==9?4:(c==32?0:2);
    return (c%5);
}
static unsigned FABLE_FASTCALL width(FableWordWrapWideChar c) {
    if (input[measured++]!=c) abort();
    return advance(c);
}
static bool space(FableWordWrapWideChar c) { return c==9 || c==13 || c==32 || c==0x3000; }
static int trim(const FableWordWrapWideChar* s,int last) {
    while (last>=0 && (space(s[last]) || s[last]==10)) --last;
    return last;
}
static int forward(const FableWordWrapWideChar* s,int i) {
    while (space(s[i])) ++i;
    if (s[i]==10) ++i;
    return s[i]?i:-1;
}
// The oracle covers the chosen alphabet using the role of each code point.
// The two punctuation types are tested on both sides of a proposed boundary.
static bool east(FableWordWrapWideChar c) {
    if (c==0xac00 || c==0x1100) return !(g_uOption&4);
    return c==0x4e00 || c==0xff0c || c==0x3010 || c==0x3000;
}
static bool permitted(const FableWordWrapWideChar* s,int i) {
    if (!i) return false;
    FableWordWrapWideChar curr=s[i],prev=s[i-1];
    bool opening=prev==0x3010 || prev==0x28;
    bool closing=curr==0xff0c || curr==0x29;
    return (space(curr) || east(curr) || east(prev)) && (!(g_uOption&1) || (!opening && !closing));
}
static int reference(const FableWordWrapWideChar* s,unsigned maxWidth,int& last) {
    last=-1; expectedReads=0;
    if (!GetWidthW || !s || !*s) return -1;
    int i=0; unsigned sum=0;
    for (;s[i] && s[i]!=10;++i) {
        sum+=advance(s[i]); ++expectedReads;
        if (sum>maxWidth) break;
    }
    if (!i) { last=trim(s,0); return forward(s,1); }
    if (s[i]==10) ++i;
    if (sum<=maxWidth) {
        last=trim(s,i-1);
        if (s[i-1]==10) return i;
        return s[i]?forward(s,i):-1;
    }
    int overflow=i;
    while (i>0) {
        if (space(s[i])) {
            last=trim(s,i);
            if (last<0) return forward(s,i+1);
            i=last+1;
        }
        if (permitted(s,i)) break;
        --i;
    }
    if (i<=0) {last=overflow-1;return overflow;}
    last=i-1;return forward(s,i);
}
static void exercise(const FableWordWrapWideChar* s,unsigned maxWidth) {
    input=s; measured=0; int last;
    int next=reference(s,maxWidth,last);
    const FableWordWrapWideChar* end=s;
    const FableWordWrapWideChar* result=WordWrap_FindNextLineW(s,maxWidth,&end);
    if (result!=(next<0?0:s+next) || end!=(last<0?0:s+last) || measured!=expectedReads) {
        fprintf(stderr,"case %u options %u max %u: expected %d/%d reads %u; got %d/%d reads %u\n",
               cases,g_uOption,maxWidth,next,last,expectedReads,result?int(result-s):-1,end?int(end-s):-1,measured);
        exit(1);
    }
    ++cases;
}
int main() {
#ifndef FABLE_TEST_WITH_WORDWRAP
    const FableWordWrapWideChar whitespace[] = {9,32,10,'a',0};
    if (WordWrap_FindNonWhiteSpaceForward(whitespace)!=whitespace+3) return 1;
#endif
    const FableWordWrapWideChar alphabet[]={65,66,32,9,13,10,0x3000,0x4e00,0xac00,0x1100,0xff0c,0x3010,0x28,0x29};
    FableWordWrapWideChar storage[10]={0}; FableWordWrapWideChar* s=storage+1;
    GetWidthW=0; exercise(alphabet,1); GetWidthW=width; exercise(0,1); exercise(s,1);
    unsigned random=0xfcfe7341;
    for (unsigned pass=0;pass<4;++pass) {
        g_uOption=(pass&1)|((pass&2)<<1);
        for (kind=0;kind<3;++kind) {
            for (unsigned a=0;a<14;++a) for (unsigned b=0;b<14;++b) {
                s[0]=alphabet[a];s[1]=alphabet[b];s[2]=0;
                for (unsigned max=0;max<=5;++max) exercise(s,max);
            }
            for (unsigned test=0;test<2048;++test) {
                for (unsigned k=0;k<7;++k) {
                    random=1664525*random+1013904223;s[k]=alphabet[(random>>16)%14];
                }
                s[7]=0;exercise(s,test%16);
            }
        }
    }
    printf("%u wide word-wrap cases, callback sequence and both result pointers checked\n",cases);
    puts("00a10390_TEST PASS");return 0;
}
