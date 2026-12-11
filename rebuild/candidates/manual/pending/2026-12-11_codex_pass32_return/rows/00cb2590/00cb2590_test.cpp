#include "engine/ImeUi.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

typedef unsigned short TCHAR;
typedef TCHAR CandidateLine[256];
static TCHAR text[253];
static CandidateLine expected;
static unsigned length;

#ifdef FABLE_TEST_LINK_SUBJECT
struct HWND__; typedef HWND__* HWND;
struct HIMC__; typedef HIMC__* HIMC;
struct tagCANDIDATELIST;
struct CandidateBlock {
    DWORD size,style,count,selection,pageStart,pageSize;
    DWORD offset[10];
    TCHAR entries[10][253];
};
static CandidateBlock block;
static unsigned calls, releases, frees;
static HKL layout;
extern bool g_bInitialized;
void (__fastcall* ImeUiCallback_DrawRect)(int,int,int,int,DWORD);
CompStringAttribute g_CaretInfo;
IMEUI_APPEARANCE gSkinIME;
struct _SkinCompStr {DWORD colorInput,colorTargetConv,colorConverted,colorTargetNotConv,colorInputErr;};
_SkinCompStr gSkinCompStr;
bool g_bCaretDraw,g_bImeEnabled;
UINT g_screenWidth,g_screenHeight,g_uCaretBlinkTime,g_uCaretBlinkLast;
TCHAR g_szMultiLineCompString[256];
void __fastcall DrawImeIndicator(){assert(false);}
bool bIsSendingKeyMessage, g_bInsertMode, g_bHorizontalReading, g_bReadingWindow;
HWND g_hwndCurr;
HIMC g_himcOrg;
DWORD g_IMECursorChars,g_dwIMELevel,g_IMECursorBytes,g_dwIMELevelSaved,g_bDisableImeCompletely;
TCHAR g_szCompositionString[256],g_szReadingString[32];
CandidateLine g_szCandidate[10];
BYTE g_szCompAttrString[256],LeadByteTable[256];
int g_iReadingError;
unsigned g_uCodePage;
const TCHAR* g_aszIndicator[5]; const TCHAR* g_pszIndicatior;
long (__stdcall* _SendMessage)(HWND,UINT,UINT,long);
long (__stdcall* _ImmGetCompositionString)(HIMC,DWORD,void*,DWORD);
void (__fastcall* _SendCompString)();
void __fastcall SetCompStringColor(){assert(false);}
void __fastcall ImeUi_FinalizeString(bool){assert(false);}
void __stdcall GetReadingString(HWND){assert(false);}
DWORD __stdcall GetImeId(UINT){return 0;}
void __fastcall SetImeApi(){assert(false);}
void __fastcall CheckToggleState(){assert(false);}
extern "C" HIMC __stdcall ImmGetContext(HWND){++calls;return (HIMC)1;}
extern "C" int __stdcall ImmReleaseContext(HWND,HIMC p){assert(p==(HIMC)1);++releases;return 1;}
extern "C" HWND __stdcall ImmGetDefaultIMEWnd(HWND){assert(false);return 0;}
extern "C" int __stdcall ImmGetConversionStatus(HIMC,DWORD*,DWORD*){assert(false);return 0;}
extern "C" int __stdcall ImmSetConversionStatus(HIMC,DWORD,DWORD){assert(false);return 0;}
static DWORD __fastcall getList(HIMC p,DWORD index,tagCANDIDATELIST** out){
    assert(p==(HIMC)1 && index==0); *out=(tagCANDIDATELIST*)&block; return sizeof(block);
}
DWORD (__fastcall* _GetCandidateList)(HIMC,DWORD,tagCANDIDATELIST**)=getList;
static void __fastcall releaseList(void* p){assert(p==&block);++frees;}
void (__fastcall* ImeUiCallback_Free)(void*)=releaseList;

static HKL __stdcall keyboard(unsigned long id){assert(id==0);return layout;}
static int __stdcall localeInfo(DWORD,DWORD type,char* output,int cap){
    assert(type==0x1004 && cap>=5);strcpy(output,"1252");return 5;
}
static int __stdcall leadByte(unsigned,BYTE){return 0;}
extern "C" {
    HKL (__stdcall* __identifier("_imp__GetKeyboardLayout@4"))(unsigned long)=keyboard;
    int (__stdcall* __identifier("_imp__GetLocaleInfoA@16"))(DWORD,DWORD,char*,int)=localeInfo;
    int (__stdcall* __identifier("_imp__IsDBCSLeadByteEx@8"))(unsigned,BYTE)=leadByte;
}
#pragma comment(lib,"user32.lib")
void __fastcall CheckInputLocale();
long __fastcall ImeUi_ProcessMessage(HWND,UINT,UINT,long,bool*);
#else
static bool g_bVerticalCand;
#include "ComposeCandidateLine.inl"
#endif

static void makeText(unsigned variant,unsigned index) {
    static const unsigned sizes[]={0,1,2,3,4,7,15,31,62,125,251,252};
    length=sizes[variant%12];
    const unsigned short alphabet[]={0x20,0xe9,0x7fff,0x3042,0x4e2d,0xd83d,0xde00,0xffff};
    for(unsigned i=0;i<length;++i) text[i]=alphabet[(i+index+variant)%8];
    text[length]=0;
}
static void renderExpected(int index,bool vertical){
    unsigned k=0;
    expected[k++]=(TCHAR)('0'+index%10);
    if(vertical) expected[k++]=' ';
    for(unsigned i=0;i<length;++i) expected[k++]=text[i];
    if(!vertical) expected[k++]=' ';
    expected[k]=0;
}
int main(){
    unsigned cases=0;
    for(unsigned vertical=0;vertical<2;++vertical){
#ifdef FABLE_TEST_LINK_SUBJECT
        layout=(HKL)(vertical?0x411:0x412);
        CheckInputLocale();
        g_bInitialized=true;
#else
        g_bVerticalCand=vertical!=0;
#endif
        for(unsigned variant=0;variant<24;++variant){
#ifdef FABLE_TEST_LINK_SUBJECT
            memset(&block,0,sizeof(block));
            block.count=block.pageSize=10;
            block.size=sizeof(block);
            for(unsigned j=0;j<10;++j){
                makeText(variant,j);
                memcpy(block.entries[j],text,2*(length+1));
                block.offset[j]=(DWORD)((char*)block.entries[j]-(char*)&block);
            }
            bool trapped=false;
            assert(ImeUi_ProcessMessage(0,0x282,(variant&1)?3:5,0,&trapped)==0 && trapped);
            assert(calls==releases && releases==frees && frees==1+variant+24*vertical);
#endif
            for(unsigned j=0;j<10;++j){
                makeText(variant,j);
                renderExpected(j+1,vertical!=0);
#ifdef FABLE_TEST_LINK_SUBJECT
                assert(memcmp(expected,g_szCandidate[j],2*(length+3))==0);
                assert(g_szCandidate[j][length+3]==0);
#else
                TCHAR guarded[258];
                for(unsigned k=0;k<258;++k) guarded[k]=0xface;
                ComposeCandidateLine(guarded+1,j+1,text);
                assert(memcmp(expected,guarded+1,2*(length+3))==0);
                assert(guarded[0]==0xface && guarded[length+4]==0xface);
#endif
                ++cases;
            }
        }
    }
    printf("%u cases\n00cb2590_TEST PASS\n",cases);
}
