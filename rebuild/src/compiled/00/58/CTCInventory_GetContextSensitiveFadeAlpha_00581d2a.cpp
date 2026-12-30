// Leaf: ?GetContextSensitiveFadeAlpha@CTCInventory@@QBEMJ@Z
// CTCInventory::GetContextSensitiveFadeAlpha(long index) const -- the alpha of a context-sensitive button: 1 while its fader is inactive
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00581D2A, oracle length 36 bytes.
// Grade: landed -- byte-exact (MATCH/RELOCATION_MATCH) and behaviour PASS under the Linux lane
//        (Wine + DDK 13.10.4035 cl.exe, 2026-10-13); the lander's winning pragma, if any, heads the file.
//
// Retail bytes:  mov eax,[esp+4] ; mov ecx,[ecx+160h] ; imul eax,eax,1Ch ; add ecx,eax ; cmp byte ptr [ecx],0 ; jne C ; fld [__real@1.0] ; jmp R ; C: call CFadeInFadeOutBase::GetAlpha ; R: ret 4
// ContextSensitiveFadeTimes (vector<CFadeInFadeOutBase>, 0x1C bytes an element) at +0x160; GetFadeInOutAlpha 0x004348D0.
#define FABLE_RETAIL_STLP_VECTOR_INDEX_START
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CFADEINFADEOUTBASE_DECLS
#define FABLE_RETAIL_CFADEINFADEOUTBASE_ISACTIVE
#define FABLE_RETAIL_CTCINVENTORYBASE_ORIGINAL_COMPLETE_METHODS_PASS22
#define FABLE_RETAIL_CTCINVENTORY_ORIGINAL_COMPLETE_CLASS_PASS22
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CDefPointer.h"
#define FABLE_RETAIL_CRGBCOLOUR
#include "engine/CRGBColour.h"
#include "engine/CFadeInFadeOutBase.h"
namespace NUISystem { class CComponent; class CList; }
#include "engine/CTCInventory.h"
#pragma optimize("s", on)

float CTCInventory::GetContextSensitiveFadeAlpha(long index) const
{
    if (!ContextSensitiveFadeTimes[index].IsActive())
        return 1.0f;
    return ContextSensitiveFadeTimes[index].GetFadeInOutAlpha();
}
