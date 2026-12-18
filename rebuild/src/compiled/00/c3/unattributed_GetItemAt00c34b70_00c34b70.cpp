// Leaf: ?GetByIndex@CEntryList@@UAEPAUCTableEntry@@K@Z
// Retail 0x00C34B70. Slot 7 at 012b4fec. Indexes that same block by one argument, omitting the redundant column. 00c34b30 constructs the list and 00c34b80 destroys it.
struct CTableEntry;
struct CEntryList {
    CTableEntry** m_pItems;                       // +0x4
    virtual CTableEntry* GetByIndex(unsigned long index);
};

CTableEntry* CEntryList::GetByIndex(unsigned long index)
{
    return m_pItems[index];
}