// CItemDispatcher::Unlock(): the load is done. Meant to turn the two lists back into arrays; retail turns the first one into an array and back into a tree.
// Leaf: ?Unlock@CItemDispatcher@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C100F0, 16 bytes.
// Identity: member of the item dispatcher (constructor 0x00C0A6D0); called by CSoundSystem::LoadBank 0x00C08D40 after a bank is loaded, as CStreamSoundBank::Unlock 0x00C0E5C0. Descriptive.
// Naming (kit C_BANK_CLASS_1, 2026-12-23): the self was ?Activate@@YIXPAUS@@@Z.
#define FABLE_RETAIL_CITEMDISPATCHER_LOCK
#include "libpk/CItemList.h"

void CItemDispatcher::Unlock()
{
    m_items.MorphToArray();
    m_items.MorphToTree();                                              // retail's own slip: the second call goes to the same list, not to m_names
}
