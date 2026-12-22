// CBankProcessor::AddDriverToGroup(unsigned long number, unsigned long group) -- when the record names a group, add the driver with that number to the manager's group (created on first use); logs "Could not find driver number <n>" for an unknown driver
// Leaf: ?AddDriverToGroup@CBankProcessor@@QAEXKK@Z
// Models (NE3, 2026-12-22): the landed libpk headers; the manager at +4 is the sound bank CScriptHost (was CSoundManager), the driver map CIndexMap_00c3abd0 (was CDriverMap).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C2E5A0, length 112 bytes (106 + int3 padding), __fastcall, `ret 8`.
// Owner: the libpk bank processor (constructed at 0x00C2E0C0, run step by step by 0x00C2EB00, which tests the log's
//   IsOk @ 0x00C307C0 after each step): data +0x00, sound manager +0x04, log +0x08, driver map +0x0C, sample map +0x3C,
//   criteria-trigger registry +0x6C, number-trigger registry +0x70, option bytes +0x74..+0x7A. No PDB covers libpk: names are descriptive.
// Caller: 0x00C2EADA (the step 0x00C2EAB0: one call per driver record, passing the record's number (+0x00) and its
//   zero-extended group word (+0x0C)).
// Callees: the driver map's Get(number) @ 0x00C3ABD0 (slot 17 by key address, the stored driver or 0), the log's AddMessage
//   @ 0x00C307E0, the stream's `__fastcall operator<<` (text @ 0x00C0DEC0, unsigned @ 0x00C0DF10), the manager's FindGroup
//   @ 0x00C0E950 (slot 17 of its +0x74 list) and CreateGroup @ 0x00C0E8E0 (`new`
//   of a 0x20-byte group, constructor 0x00C1E6D0), the group's AddDriver @ 0x00C1E780.
// Name: the catalog's `EventTrigger_ProcessSingleDriver` is a guess; descriptive.
// Shape: the group test comes before ebx/ebp are saved (shrink-wrapped early return); the number lives in ebp for the
//   lookup and the message; the found-or-created group is one local, so both calls feed the single AddDriver call.
#define FABLE_RETAIL_BANK_LOAD_WRAPPER_PASS23
#define FABLE_RETAIL_CSTRING_BUILDERS
#define FABLE_RETAIL_CBANKPROCESSOR_ADDSAMPLE
#define FABLE_RETAIL_SCRIPT_HOST_DRIVER_GROUPS
#include "libpk/CBankProcessor.h"
#include "libpk/CDriverGroup.h"

void CBankProcessor::AddDriverToGroup(unsigned long number, unsigned long group)
{
    if (!group)
        return;
    CDriver* driver = static_cast<CDriver*>(m_drivers.Get(number));
    if (!driver) {
        m_pLog->AddMessage() << "Could not find driver number " << number;
        return;
    }
    CDriverGroup* driverGroup = m_pManager->FindGroup(group);
    if (!driverGroup)
        driverGroup = m_pManager->CreateGroup(group);
    driverGroup->AddDriver(driver);
}
