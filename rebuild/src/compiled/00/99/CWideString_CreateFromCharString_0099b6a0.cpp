//
// Body ported onto the shared headers from the Codex pass 33 unit respell/0099b6a0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?CreateFromCharString@CWideString@@SI?AV1@ABVCCharString@@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CTCQUESTCOMPLETIONUI_DESCRIPTION
#include "fable_string.h"

CWideString FABLE_FASTCALL CWideString::CreateFromCharString(const CCharString& text)
{
    return CWideString(text);
}
