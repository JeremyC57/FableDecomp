// CEngineSubPrimitiveText::CEngineSubPrimitiveText(void* primitive) -- the inlined CEngineSubPrimitiveBase (CBase, the primitive at +0xc, the cleared link at +0x10), this class's vtable, then the text string at +0x2c default-constructed out of line
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BC7A50, length 40 bytes.
// Callees: CBaseClassNonCopyable::CBaseClassNonCopyable @ 0x0099A2F0, CWideString::CWideString() @ 0x0099AED0 (on +0x2c). Vtable 0x012A6858 = CEngineSubPrimitiveText (rtti-vtables.tsv). Shape:
// the base's stores precede the vtable (its own vtable store is absent: `__declspec(novtable)` on the base here), the string's `lea ecx` is scheduled early.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00bc7a50 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??0CEngineSubPrimitiveText@@QAE@PAVCEngineInternalPrimitiveText@@@Z
// Flags: /O2 /Oy /W3
// FableWin 02EBF220 and the complete type in CEngineSubPrimitiveText.h.
#define FABLE_RETAIL_PASS22_PRIMITIVE_IMPLICIT_DESTRUCTORS
#define FABLE_RETAIL_CENGINESUBPRIMITIVEBASE_PORTABLE_NEW_PASS23
#define FABLE_RETAIL_PROJECT_TEXT_PASS27
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED
#include "engine/CEngineInternalPrimitiveText.h"
#include "engine/CEngineSubPrimitiveText.h"
CEngineSubPrimitiveText::CEngineSubPrimitiveText(CEngineInternalPrimitiveText* parent)
    : CEngineSubPrimitiveBase(parent) {}
