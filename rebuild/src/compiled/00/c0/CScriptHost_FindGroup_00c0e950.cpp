// CScriptHost::FindGroup(unsigned long group) -- looks a driver group up by number in the group registry at +0x74 (virtual slot 17, the key passed by reference) and returns it (or NULL)
// Leaf: ?FindGroup@CScriptHost@@QAEPAUCDriverGroup@@K@Z
// Naming (NE3, 2026-12-22): class CScriptHost, the landed class of the bank (class table 0x012B25A8, libpk/CScriptHost.h); was CSoundManager.
// Vendor naming wave V1 (one address, one name): 0x00C0E950 ?FindGroup@CSoundManager@@QAEPAUCDriverGroup@@K@Z (was ?FindGroup@CScriptHost@@QAEPAUCDriverGroup@@K@Z)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C0E950, 17 bytes: mov eax,[ecx+74h] ; add ecx,74h ; lea edx,[esp+4] ;
//   push edx ; call [eax+44h] ; ret 4
// Naming (sweep1, 2026-10-25): was landed as `CIsThingAlive::operator()` (a propagated manifest label). FINDINGS
//   chunk 436: the landed CBankProcessor::AddDriverToGroup 0x00C2E5A0 calls it (0x00C2E5E9) before CreateGroup
//   0x00C0E8E0; the other caller is 0x00C2C844.
// Owner: `this` is the libpk object of vtable 0x012B25A8, landed under agent431's descriptive class CSoundManager (QueueEvent
//   0x00C0E9E0, ClearEvents 0x00C0EA10, DeleteAllScripts 0x00C0EAF0, ...; ctor 0x00C0EDF0, dtor 0x00C0ECE0): these factories
//   sit in its translation unit between its slot-5 TryActivate 0x00C0E600 and QueueEvent, and FindGroup reads the
//   registry its destructor tears down at +0x74. The bank processor holds it at +4 (agent436 called it the sound
//   manager / CSoundManager). No PDB covers libpk: descriptive names.
#define FABLE_RETAIL_CSEGMENTFILE_DEFERRED_BANK_PASS23
#define FABLE_RETAIL_SCRIPT_HOST_DRIVER_GROUPS
#include "libpk/CScriptHost.h"

CDriverGroup* CScriptHost::FindGroup(unsigned long number)
{
    return Groups.FindByKey(number);
}
