// CItemDispatcher::CItemDispatcher() -- builds the two item lists
// Leaf: ??0CItemDispatcher@@QAE@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C0A6D0, 115 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Stores the tables 0x012B1C40 (at +0) and 0x012B1B78 (at +0x10) and no table of its own: the lists are members. The class is the one CItem::Attach and Detach take, and its destructor 0x00C10320 hands them its own address.
// Naming (kit NE3_ITEM_LISTS_1, 2026-12-23): the class was CCombatAbilityStrafeDef_00c0a6d0 here, and CSteeringList, CNavButton_00c0edf0 and others in the callers.
#include "libpk/CItemList.h"

CItemDispatcher::CItemDispatcher()
    : m_items(1)
    , m_names(1)
{
}
