// CBankProcessor::AddEvent(const CEventRecord& record) -- register the record's criteria-string trigger (not as a sub-event); when sub-events are enabled (+0x76) a record whose name ends in "_SUBn" is skipped here (AddSubEvent handles it)
// Leaf: ?AddEvent@CBankProcessor@@QAEXABUCEventRecord@@@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C2E8D0, length 144 bytes (129 + int3 padding), __fastcall, `ret 4`.
// Owner: the libpk bank processor (constructed at 0x00C2E0C0, run step by step by 0x00C2EB00, which tests the log's
//   IsOk @ 0x00C307C0 after each step): data +0x00, sound manager +0x04, log +0x08, driver map +0x0C, sample map +0x3C,
//   criteria-trigger registry +0x6C, number-trigger registry +0x70, option bytes +0x74..+0x7A. No PDB covers libpk: names are descriptive.
// Caller: 0x00C2EA53 (AddEvents). Callees: CString's copy constructor @ 0x00C0DAB0 and destructor @ 0x00C0BA40,
//   CSubEventName::IsSubEvent @ 0x00C2ECD0 (same TU: strlen > 5 and strncmp("_SUB", name + len - 5, 4) == 0), AddEventTrigger(record,
//   subEvent) @ 0x00C2E7A0 (registers the criteria-string trigger; "Duplicate event trigger for criteria string '").
// Name: the catalog's `AnimationEvent_Process` is a guess; descriptive.
// Shape: built under /EHsc. The name copy lives in the dead argument slot. Retail stores NO EH state between the copy's
//   construction and IsSubEvent, and builds the frame `mov eax,fs:[0]` first: the helper's body is in the TU and calls
//   only C runtime functions, so VC7.1 knows it cannot throw -- hence the same-TU body. The copy is a block-scoped local destroyed
//   on both exits of the test.
// Local (2026-12-23): not a plain CString. The unwind funclets 0x01213C2C and 0x01213C3E destroy it through 0x00C2EBA0, a destructor of its own
//   (`jmp ~CString`), while the normal path calls ~CString 0x00C0BA40 directly: an inline destructor, expanded there. Funclets of a plain
//   CString local or member jump to 0x00C0BA40 (0x01214E30). Class and method names are descriptive; the option is CLoadBankOptions::
//   AllowSubEventDecoding (Ego_r.pdb, FableWin.pdb), which the copies at 0x00C08EA5 and 0x00C16D2E carry to +0x76.
// TU: Option S. This file also holds AddSubEvent 0x00C2E960 and the four functions of the local's class: 0x00C2E0A0, 0x00C2EBA0, 0x00C2ECD0 and
//   0x00C2ED20. Likely one source file, not proven (libpk has no PDB).
extern "C" unsigned int __cdecl strlen(const char* text);
extern "C" __declspec(dllimport) int __cdecl strncmp(const char* a, const char* b, unsigned int count);   // MSVCR71 (IAT 0x01440138)
#pragma intrinsic(strlen)

#define FABLE_RETAIL_BANK_SAMPLE_TRIGGERS_PASS23
#define FABLE_RETAIL_CSTRING_BUILDERS
#define FABLE_RETAIL_CSTRING_ASSIGN_SETAT
#define FABLE_RETAIL_CBANKRECORDS_SERIALISE
#define FABLE_RETAIL_CBANKPROCESSOR_ADDEVENTTRIGGER
#define FABLE_RETAIL_CBANKPROCESSOR_ADDEVENT
#include "libpk/CBankProcessor.h"
#include "libpk/CSubEventName.h"

void CBankProcessor::AddEvent(const CEventRecord& record)             // 0x00C2E8D0
{
    if (m_bAllowSubEventDecoding) {
        CSubEventName name(record.m_name);
        if (name.IsSubEvent())
            return;
    }
    AddEventTrigger(record, false);
}

void CBankProcessor::AddSubEvent(const CEventRecord& record)          // 0x00C2E960
{
    if (!m_bAllowSubEventDecoding)
        return;
    CSubEventName name(record.m_name);
    if (name.IsSubEvent()) {
        name.RemoveSuffix();
        CEventRecord subRecord(record);
        subRecord.m_name = name;
        AddEventTrigger(subRecord, true);
    }
}

bool CSubEventName::IsSubEvent() const                                // 0x00C2ECD0
{
    return strlen(*this) > 5 && strncmp("_SUB", (const char*)*this + strlen(*this) - 5, 4) == 0;
}

void CSubEventName::RemoveSuffix()                                    // 0x00C2ED20
{
    if (SafeStrlen(m_pchData) > 5)
        SetAt(SafeStrlen(m_pchData) - 5, 0);
}
