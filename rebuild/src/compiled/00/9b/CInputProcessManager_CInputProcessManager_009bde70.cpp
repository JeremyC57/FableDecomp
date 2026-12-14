//
// Body ported onto the shared headers from the Codex pass 33 unit respell/009bde70 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??0CSubTitle@@QAE@XZ
// Flags: /O2 /Oy /W3
// FableWin identifies the default constructor. The two string members start at +4 and +8.
#include <new>
#define FABLE_RETAIL_MOVIE_PARSE_PASS29
#define FABLE_RETAIL_CSUBTITLE_STRUCT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CCountedPointer.h"
#include "engine/CMovieSubtitles.h"

namespace {
// Fidelity: scaffolding, not retail. Instantiate the existing inline default constructor without also destroying it.
template<class T> void ConstructSubtitle(void* storage)
{
    new (storage) T;
}
template void ConstructSubtitle<CSubTitle>(void*);
}
