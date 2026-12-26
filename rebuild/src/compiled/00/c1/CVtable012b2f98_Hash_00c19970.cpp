// PKCEventTriggers::GetHashCode(text) -- slot 0: the Jenkins hash of a text (seed 0), or 0xFFFFFFFF for a null pointer
// Leaf: ?GetHashCode@PKCEventTriggers@@UAEIPBD@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C19970, 45 bytes, thiscall `ret 4` on the null path; else the inline strlen loop, then a tail jump into the __fastcall
//   JenkinsHashBuffer 0x00C1D500 with the seed 0 written over the slot of the argument. CString::GetHash 0x00C0DBB0 calls the same hash the same way.
//   Table (kit C_PKTABLES_4): the class is that of libpk/PKCEventTriggers.h, table 0x012B2F98.
// Descriptive: libpk has no PDB; the class is named after the interface LHA::CEventTriggers, whose record in both PDBs gives the name and the prototype of this slot.
// Naming (kit C_PKTABLES_4, 2026-12-25): the self was ?Hash@CVtable_012b2f98@@UAEKPBD@Z.
#include <string.h>
#include "libpk/PKCEventTriggers.h"

unsigned long __fastcall JenkinsHashBuffer(const char* data, unsigned long length, unsigned long seed);   // 0x00C1D500

unsigned int PKCEventTriggers::GetHashCode(const char* text)
{
    if (!text)
        return 0xFFFFFFFF;
    return JenkinsHashBuffer(text, strlen(text), 0);
}
