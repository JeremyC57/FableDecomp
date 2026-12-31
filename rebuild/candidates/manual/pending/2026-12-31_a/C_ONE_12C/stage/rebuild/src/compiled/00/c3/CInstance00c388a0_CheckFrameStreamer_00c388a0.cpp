// CInstance::CheckFrameStreamer() -- AI-library instance: log ".\CInstance.cpp(8) : Null frame streamer" when the frame streamer is missing and "(9) : ESTATE" when the state is not 2, then return the streamer's ready test (slot 1) chained into its slot-3 result
// Leaf: ?CheckFrameStreamer@CInstance@@QAEJXZ
// Retail 0x00C388A0, 384 bytes, EH frame (/EHsc), plain `ret`. Label: catalogued as CTCActivationReceptor::OnStateTransitionCheck
// (propagated); the body is AI steering-library code (the ".\CInstance.cpp" assert strings 0x012B542C), called once from
// 0x00C38F73 (CInstance::Update). Class of libpk/CInstance.h; descriptive names (libpk has no PDB or RTTI).
// Callees: the library string's Append(const char*) 0x00C0DEC0 / AppendNumber(long) 0x00C0DF00 (`__fastcall` builders),
// ~string 0x00C0BA40, the empty trace temporary 0x00C16750; globals: the shared empty string 0x0139C900 and the optional
// log sink 0x0143BB2C. Strings "(" 0x0122E028, ") : " 0x012B1AE4, "Null frame streamer" 0x012B5418, "ESTATE" 0x012B5410,
// "\n" 0x0129B208.
// Layout (descriptive): frame streamer +0x16C (vtable slots 1 and 3), state +0xF8.
// Shape: the landed assert-stream model (CPointerArray_00c324f0::GetChecked 0x00C324F0): each check is a block holding the
// stack string (EH states 0 and 1) followed by its own empty trace temporary (two frame bytes); the zero ready result is
// returned through eax as is.
// Flags: /EHsc
#define FABLE_RETAIL_CSTRING_BUILDERS
#define FABLE_RETAIL_CSTRING_ALLOCCOPY
#define FABLE_RETAIL_CSTRING_DEFAULT_CTOR
#include "engine/CString.h"
#define FABLE_RETAIL_CCODAFRAMESTREAMER_PASS23
#include "libpk/CCodaFrameStreamer.h"
#include "libpk/CInstance.h"

long CInstance::CheckFrameStreamer()
{
    if (!m_pFrameStreamer) {
        {
            CString line;
            line << ".\\CInstance.cpp" << "(" << 8L << ") : " << "Null frame streamer" << "\n";
            if (g_pfnAssertHook)
                g_pfnAssertHook(line.m_pchData);
        }
        CDebugBreak();
    }
    if (m_state != 2) {
        {
            CString line;
            line << ".\\CInstance.cpp" << "(" << 9L << ") : " << "ESTATE" << "\n";
            if (g_pfnAssertHook)
                g_pfnAssertHook(line.m_pchData);
        }
        CDebugBreak();
    }
    long frames = m_pFrameStreamer->GetFreeFrameCount();
    if (!frames)
        return frames;
    return reinterpret_cast<long>(m_pFrameStreamer->GetFrame());
}
