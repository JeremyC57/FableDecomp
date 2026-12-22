// CConstraintRepeat_00c38470::DeleteMe() -- under the library's lock, ask the program to remove and delete this channel
// Leaf: ?DeleteMe@CConstraintRepeat_00c38470@@UAEXXZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C38410, 91 bytes, EH-framed for the scoped lock.
// Name: descriptive: slot 0 of the class table 0x012B53B0; the slot is DeleteMe in the LHA::CChannel type records of Ego_r.pdb and FableWin.pdb. The class carries the address of its destructor.
// Callee: 0x00C2C8F0 takes the channel out of the program owner's two lists and deletes it through slot 3. Its landed name is a stand-in and is used as it is.
#include "libpk/PKCProtectionInstance.h"
#include "libpk/CConstraintRepeat_00c38470.h"
extern PKCCriticalSection g_lock_0143bb14;        // 0x0143BB14

struct CEvent_00c2c8f0;
struct CCombat_00c2c8f0 { void HandleBlockParryEvent(CEvent_00c2c8f0* event); };   // 0x00C2C8F0

void CConstraintRepeat_00c38470::DeleteMe()
{
    PKCProtectionInstance lock(&g_lock_0143bb14);
    reinterpret_cast<CCombat_00c2c8f0*>(m_pProgram)->HandleBlockParryEvent(reinterpret_cast<CEvent_00c2c8f0*>(this));
}
