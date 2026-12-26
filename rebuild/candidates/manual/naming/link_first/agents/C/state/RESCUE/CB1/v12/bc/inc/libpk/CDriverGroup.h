#ifndef FABLE_LIBPK_CDRIVERGROUP_H
#define FABLE_LIBPK_CDRIVERGROUP_H
// CDriverGroup -- a numbered group of a sound bank's drivers, 0x20 bytes. DESCRIPTIVE: libpk has no PDB and no RTTI for it. The class and the names
// AddDriver, CreateGroup and FindGroup are landed: CBankProcessor::AddDriverToGroup 0x00C2E5A0 ("Could not find driver number ") finds the bank's
// group by number or creates it (0x00C0E8E0, 0x20 bytes) and adds the driver.
//   constructor 0x00C1E6D0, destructor 0x00C1E850, AddDriver 0x00C1E780, RemoveDriver 0x00C1E7D0, RemoveAllDrivers 0x00C1E800.
// The bank (class CScriptHost, constructor 0x00C0EBC0) keeps its groups in the list at +0x74 (class table 0x012B23F0): libpk/CScriptHost.h with FABLE_RETAIL_SCRIPT_HOST_DRIVER_GROUPS.
// The pointer-array functions the group calls (Grow 0x00C1E640, Remove 0x00C1E900, destructor 0x00C1E600) are landed for the element CBlendEntry*;
// every pointer array of this size shares them, so the arrays keep that element type and the drivers are cast.
// The includer sets the FABLE_RETAIL_CPTRARRAY_* opt-ins that its row needs.
#include "libpk/CPtrArray.h"
#ifdef FABLE_RETAIL_BANK_CLASS                 // opt-in (kit C_BANK_CLASS_1): the bank by its one name; the old one goes with C_BANK_CLASS_2
class CStreamSoundBank; typedef CStreamSoundBank CScriptHost;
#else
class CScriptHost;
#endif
struct CDriver;
struct CBlendEntry;
struct CDriverGroup {
    CScriptHost*            m_pBank;                // +0x00
    unsigned long           m_number;               // +0x04
    CPtrArray<CBlendEntry*> m_loopingDrivers;       // +0x08 loop count -1
    CPtrArray<CBlendEntry*> m_otherDrivers;         // +0x14
    CDriverGroup(CScriptHost* bank, unsigned long number);
    ~CDriverGroup();
    void AddDriver(CDriver* driver);
    void RemoveDriver(CDriver* driver);
    void RemoveAllDrivers();
#ifdef FABLE_RETAIL_CDRIVERGROUP_COUNTS
    unsigned long GetOtherDriverCount() const;         // 0x00C1E750, the size of the second list
#endif
#if defined(FABLE_RETAIL_BANK_LISTS) || defined(FABLE_RETAIL_BANK_CLASS)
    const unsigned long& GetNumber() const { return m_number; }        // the key of CDriverGroupList (libpk/CStreamSoundBank.h)
#endif
};
#endif // FABLE_LIBPK_CDRIVERGROUP_H
