// CWideString::SetLength(long) -- clear, resize a private copy, or allocate space-filled string storage
// Retail 0x0099BC50, 162 bytes. String/data layouts use fable_string.h; that header omits
// SetLength and keeps storage_ private, so this method view preserves its one-pointer ABI.
// MakeOwnCopyOfData0099B560, resize0099CD60, initialize0099CA70; free00BFEA14/delete00BFE9BC.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/0099bc50 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?SetLength@CWideString@@QAEXJ@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CWIDESTRING_TOCHARSTRING_BODY
#define FABLE_RETAIL_CWIDESTRING_SPRINTF_ORIGINAL
#define FABLE_RETAIL_CWIDESTRING_MAKEOWNCOPYOFDATA
#define FABLE_RETAIL_WIDE_LENGTH_PASS33
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_GETCHAR
#define FABLE_RETAIL_CTCQUESTCOMPLETIONUI_DESCRIPTION
#include "fable_string.h"

void CWideString::SetLength(long length)
{
    if (length == 0)
        SetString(0);
    else if (PStringData) {
        MakeOwnCopyOfData();
        PStringData->Resize(length);
    } else {
        PStringData = AllocStringData(length);
    }
}
