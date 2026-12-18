// Leaf: ?GetAt@CEntryList@@UAEPAUCTableEntry@@KK@Z
// Retail 0x00C34B60. Slot 6 at 012b4fec. Uses the row index to read the pointer block at +4, ignoring the column because each row has one entry. 00c34b30 constructs the list and 00c34b80 destroys it.
struct CTableEntry;
struct CEntryList {
    CTableEntry** m_pItems;                       // +0x4
    virtual CTableEntry* GetAt(unsigned long index, unsigned long unused1);
};

CTableEntry* CEntryList::GetAt(unsigned long index, unsigned long unused1)
{
    return m_pItems[index];
}