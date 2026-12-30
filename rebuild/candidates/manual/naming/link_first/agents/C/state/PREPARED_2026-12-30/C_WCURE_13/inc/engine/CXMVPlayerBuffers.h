#ifndef FABLE_ENGINE_CXMVPLAYERBUFFERS_H
#define FABLE_ENGINE_CXMVPLAYERBUFFERS_H
// Chunk 2051 (row 0x0042EC7C CNewFrontendGameComponent::Run). Ego_r.pdb CXMVPlayerBuffers (0x10 bytes): vptr +0x00 (Run deletes it
// through slot 0, 0x0042F232), InputBuffer +0x04, PlaybackBuffer +0x08, CurrentSize +0x0C. Ctor ??0CXMVPlayerBuffers@@QAE@XZ 0x0042DB40.
#include "rebuild_abi.h"
#ifdef FABLE_RETAIL_CXMVPLAYERBUFFERS_BASE
// Opt-in (row 0x009BC8F0): the base of the RTTI of vtable 0x01230C34 (the destructor ends in ??1CBaseClassNonCopyable@@MAE@XZ 0x0099A300). Same layout.
#include "engine/CBaseClassNonCopyable.h"
class CXMVPlayerBuffers : public CBaseClassNonCopyable {
#else
class CXMVPlayerBuffers {
#endif
public:
    CXMVPlayerBuffers();                                                      // 0x0042DB40
    virtual ~CXMVPlayerBuffers();                                             // slot 0
private:
    char* InputBuffer;                                                        // +0x04
    char* PlaybackBuffer;                                                     // +0x08
    unsigned long CurrentSize;                                                // +0x0C
};
FABLE_STATIC_ASSERT_AT(15, sizeof(CXMVPlayerBuffers) == 0x10);
#endif
