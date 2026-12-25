// PKCDefaultFileManager::GetUnitSize() -- the sector size at +0x84.
// Leaf: ?GetUnitSize@PKCDefaultFileManager@@QAEKXZ
// Naming (R1, 2026-12-24): the self was ?Getter_Field84@@YIIPAUCObj@@@Z.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C19F90.
class PKCDefaultFileManager { public:
    unsigned char m_pad00[0x84];
    unsigned long m_unitSize;                       // +0x84
    unsigned long GetUnitSize();
};
unsigned long PKCDefaultFileManager::GetUnitSize()
{
    return m_unitSize;
}
