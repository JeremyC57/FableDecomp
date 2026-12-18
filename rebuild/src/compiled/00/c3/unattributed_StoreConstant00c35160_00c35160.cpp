// Leaf: ?Remove@CSingleItemTable@@UAEXKK@Z
// Retail 0x00C35160. Slot 8 at 012b504c. Clears the sole entry at +4, ignoring both indexes. Constructor 00c35170 initializes the single entry at +4 to null.
struct CTableEntry;
struct CSingleItemTable {
    CTableEntry* m_value;                      // +0x4
    virtual void Remove(unsigned long unused0, unsigned long unused1);
};

void CSingleItemTable::Remove(unsigned long unused0, unsigned long unused1)
{
    m_value = 0;
}