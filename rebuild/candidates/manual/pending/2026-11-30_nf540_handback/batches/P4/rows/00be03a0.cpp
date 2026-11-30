// CEngineStaticMapFileBlockManager::SetBankFileEntry(CCountedPointer<CBankFileAsyncData> entry) -- assign the by-value counted pointer to the member at +0 (release the old block at zero, copy both words, add a reference), then the argument's own release as it dies
// Leaf: ?SetBankFileEntry@CEngineStaticMapFileBlockManager@@QAEXV?$CCountedPointer@VCBankFileAsyncEntry@@@@@Z
// Naming (NF540, 2026-11-30; NF533-1): Ego_r.pdb / FableWin.pdb ?SetBankFileEntry@CEngineStaticMapFileBlockManager@@QAEXV?$CCountedPointer@VCBankFileAsyncEntry@@@@@Z (the
//   argument is a CCountedPointer<CBankFileAsyncEntry> by value), the spelling the landed 0x00B41E50 binds here; engine/
//   CEngineStaticMapFileBlockManager.h declares it so (FABLE_RETAIL_CENGINESTATICMAPFILEBLOCKMANAGER_SETBANKFILEENTRY). The local
//   CCountedPointer_00be03a0 / SCountBlock stand-ins move onto the shared engine/CCountedPointer.h (Data +0, Info +4; CCPPointerInfo
//   RefCount +0, DeleteFunc +4, Data +8: the stand-ins' layout); its inline operator= and destructor are the assignment and the
//   argument's release. Was ?SetBankFileEntry@CEngineStaticMapFileBlockManager@@QAEXUCCountedPointer_00be03a0@@@Z.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BE03A0, length 88 bytes.
// Callees: the count block's destroy (slot +4, the object at +8 in ecx) and operator delete @ 0x00BFE9BC, twice (the member's old block, the argument's block).
// Shape: the inlined operator= compares the count blocks (`cmp eax,edi ; je`), releases the old one, copies the two words and `inc [edi]`; the argument's inlined
// destructor then drops its count (its field clears are dead and dropped); `ret 8`.
#include "engine/CCountedPointer.h"

class CBankFileAsyncEntry;

class CEngineStaticMapFileBlockManager { public:
    CCountedPointer<CBankFileAsyncEntry> m_bankFileEntry;   // +0x00
    void SetBankFileEntry(CCountedPointer<CBankFileAsyncEntry> entry);
};

void CEngineStaticMapFileBlockManager::SetBankFileEntry(CCountedPointer<CBankFileAsyncEntry> entry)
{
    m_bankFileEntry = entry;
}
