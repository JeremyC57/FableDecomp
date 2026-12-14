// Flags: /O2 /Oy /W3
// Leaf: ?TokenizeA@WordWrap_String@@QAEHPAPAD@Z
#define FABLE_RETAIL_WORDWRAP_PASS32
#define FABLE_RETAIL_WORDWRAP_CHARACTER_PREDICATES_PASS32
#define FABLE_RETAIL_WORDWRAP_LOCAL_BREAK_PASS33
#include "engine/WordWrap.h"
#include <stddef.h>
#include <string.h>
#if defined(_MSC_VER)
#include <malloc.h>
#define WORDWRAP_STACK_ALLOC _alloca
#define WORDWRAP_IMPORT __declspec(dllimport)
#else
#include <alloca.h>
#define WORDWRAP_STACK_ALLOC alloca
#define WORDWRAP_IMPORT
#endif
#ifdef _MSC_VER
extern "C" size_t __cdecl wcslen(const WordWrapCharacter*);
#else
static size_t WordWrapLength(const WordWrapCharacter* s) {
    const WordWrapCharacter* end=s;
    while (*end) ++end;
    return end-s;
}
#endif
extern "C" WORDWRAP_IMPORT int FABLE_STDCALL MultiByteToWideChar(unsigned int,unsigned long,const char*,int,WordWrapCharacter*,int);
extern "C" WORDWRAP_IMPORT int FABLE_STDCALL WideCharToMultiByte(unsigned int,unsigned long,const WordWrapCharacter*,int,char*,int,const char*,int*);

int WordWrap_String::TokenizeA(char** ppszDest)
{
    if (ppszDest) {
        if (m_pszFirstToken)
            delete[] m_pszFirstToken;
        m_pszFirstToken=new char[strlen(m_pszSource)+m_iTokens];
    }
    int iTokens=0;
    int iSize=MultiByteToWideChar(g_uCP,0,m_pszSource,-1,0,0);
    WordWrapCharacter* pwch=static_cast<WordWrapCharacter*>(WORDWRAP_STACK_ALLOC(iSize*sizeof(WordWrapCharacter)));
    bool bHeapUsed=false;
    if (!pwch) {
        bHeapUsed=true;
        pwch=new WordWrapCharacter[iSize];
    }
    if (MultiByteToWideChar(g_uCP,0,m_pszSource,-1,pwch,iSize)) {
        const WordWrapCharacter* pToken=pwch+1;
        const WordWrapCharacter* pBegin=pwch;
        char* pszFirstToken=m_pszFirstToken;
#ifdef _MSC_VER
        int nLength=wcslen(pwch);
#else
        int nLength=static_cast<int>(WordWrapLength(pwch));
#endif
        for (int i=0;i<nLength;++i,++pToken) {
            if (WORDWRAP_BREAK_AT(pToken,0) || !*pToken) {
                if (ppszDest) {
                    int iBytes=WideCharToMultiByte(g_uCP,0,pBegin,pToken-pBegin,0,0,0,0);
                    *ppszDest=pszFirstToken;
                    WideCharToMultiByte(g_uCP,0,pBegin,pToken-pBegin,*ppszDest,iBytes,0,0);
                    (*ppszDest)[iBytes]=0;
                    ++ppszDest;
                    pszFirstToken+=iBytes+1;
                } else ++iTokens;
                pBegin=pToken;
            }
        }
    }
    if (bHeapUsed) delete[] pwch;
    return iTokens;
}
