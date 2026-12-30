// CInstanceManager::UseInstance(unsigned int index, const SThemeRequest* request) -- start the request on instance[index]: hand the instance the file manager, the request's file name, seek type, seek offset and loop count, the reader parameters at the start of the manager, the balance gain and the fade-in time
// Leaf: ?UseInstance@CInstanceManager@@QAEXIPBUSThemeRequest@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2D260, 66 bytes, thiscall, `ret 8`.
// Identity: libpk's CInstanceManager (the file string `.\CInstanceManager.cpp` of the landed Assign 0x00C2D5E0); its two
//   callers are the landed Update 0x00C2D490 and Assign 0x00C2D5E0. No PDB covers libpk: names are
//   descriptive. Label correction: the manifest row "CEditTransactionSetEngineTheme::Redo" is propagated, and the old
//   "stack-imbalanced" park misread the shape: the six request pushes are the first arguments of the 8-argument
//   (`ret 20h`) instance call, and the name-string getter between them takes no stack arguments.
// Callees: PKCWideString::operator const unsigned short* 0x00C16890 (a `jmp` to 0x00C16800: null or the string buffer), CInstance::Setup 0x00C38CD0
//   (eight dwords, `ret 20h`).
// Layout: libpk/CInstanceManager.h. The function only reads the request.
// Shape: right-to-left arguments; the getter call is the second argument, evaluated after the six pushed words.
#define FABLE_RETAIL_CINSTANCEMANAGER_INSTANCES
#define FABLE_RETAIL_CINSTANCE_PLAYBACK
#define FABLE_RETAIL_PKCWIDESTRING_TEXT_OPERATORS
#include "libpk/CInstanceManager.h"

void CInstanceManager::UseInstance(unsigned int index, const SThemeRequest* request)
{
    m_instances[index].Setup(m_pFiles, request->FileName, request->SeekType, request->SeekOffset, request->LoopCount, m_segment, request->BalanceGain, request->FadeIn);
}
