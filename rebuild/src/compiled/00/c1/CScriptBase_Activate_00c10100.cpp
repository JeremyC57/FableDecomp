// CItemDispatcher::Lock(): a load follows, the two lists become trees, which take new items faster.
// Leaf: ?Lock@CItemDispatcher@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C10100, 18 bytes.
// Identity: member of the item dispatcher (constructor 0x00C0A6D0); called by CSoundSystem::LoadBank 0x00C08D40 before a bank is loaded, as CStreamSoundBank::Lock 0x00C0E5E0. Descriptive.
// Naming (kit C_BANK_CLASS_1, 2026-12-23): the self was ?Act@C@@QAEXXZ.
#define FABLE_RETAIL_CITEMDISPATCHER_LOCK
#include "libpk/CItemList.h"

void CItemDispatcher::Lock()
{
    m_items.MorphToTree();
    m_names.MorphToTree();
}
