// DeleteMediaType(AM_MEDIA_TYPE* pmt) -- free a media type that CoTaskMemAlloc made: its format block, its interface, then itself
// Vendor-proof: strmbase-dxsdk-sum2004(BaseClasses/mtype.cpp) ?DeleteMediaType@@YGXPAU_AMMediaType@@@Z -- 71 bytes verified against Fable.exe 0x00CB1F20
// Leaf: ?DeleteMediaType@@YGXPAU_AMMediaType@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CB1F20, oracle length 69 bytes.
// Callees: CoTaskMemFree (ole32, IAT 0x01440630, loaded once into ebx), IUnknown::Release (virtual slot 2 of pUnk).
//
// Retail bytes:  push esi ; mov esi,[esp+8] ; test esi,esi ; je E ; mov eax,[esi+40h] ; test eax,eax ; push ebx ; mov ebx,[__imp_CoTaskMemFree] ; je A ;
//                mov eax,[esi+44h] ; push eax ; call ebx ; mov dword ptr [esi+40h],0 ; mov dword ptr [esi+44h],0 ; A: mov eax,[esi+3Ch] ; test eax,eax ; je B ;
//                mov ecx,[eax] ; push eax ; call [ecx+8] ; mov dword ptr [esi+3Ch],0 ; B: push esi ; call ebx ; pop ebx ; E: pop esi ; ret 4
// The argument comes from the stack (`ret 4`, ecx unused). FreeMediaType's body stands in it (mtype.cpp).
// Naming (kit C_DSHOWTAB_1): the self was ?FreeComRecord_00cb1f20@@YGXPAUSComRecord_00cb1f20@@@Z.
#define FABLE_RETAIL_CDYNAMICOUTPUTPIN_PASS23
#define FABLE_RETAIL_CBASEVIDEORENDERER
#include "engine/CMediaType.h"
extern "C" __declspec(dllimport) void __stdcall CoTaskMemFree(void* block);   // IAT 0x01440630

void __stdcall DeleteMediaType(_AMMediaType* pmt)
{
    if (pmt != 0) {
        if (pmt->cbFormat != 0) {
            CoTaskMemFree(pmt->pbFormat);
            pmt->cbFormat = 0;
            pmt->pbFormat = 0;
        }
        if (pmt->pUnk != 0) {
            pmt->pUnk->Release();
            pmt->pUnk = 0;
        }
        CoTaskMemFree(pmt);
    }
}
