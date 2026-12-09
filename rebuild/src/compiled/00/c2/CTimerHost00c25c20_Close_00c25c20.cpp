// CTimerHost::~CTimerHost() -- run the timer manager's shutdown @ 0x00C25A50, destroy and free the owned object at +0x14 (destructor @ 0x00C354A0, operator delete @ 0x00BFE9BC), null the pointer
// Vendor naming V2 (plan phase 1, one address, one name): 0x00C354A0 ??1CInputObject_00c48290@@QAE@XZ (was ??1CScriptModule_00c354a0@@QAE@XZ)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C25C20, length 48 bytes.
// Callees: PKCTimerManager::InitiateShutdown @ 0x00C25A50 (on the +0 timer manager; manifest "PKCTimerManager_Close"), the owned object's destructor @ 0x00C354A0 (the landed CScriptModule_00c354a0, non-virtual),
// operator delete @ 0x00BFE9BC. Shape: the pointer in edi, the destroy chain written out (`~T(); operator delete`) so no `??_G` is used, the null store after the join (`pop edi` first).
// Leaf: ??1CTimerHost@@QAE@XZ
// Name (run timer, R-NFB20-2 (b) closure, 2026-12-09; was the made-up ?Close@CTimerHost_00c25c20@@QAEXXZ): the destructor of the 0x18-byte
//   CTimerHost that CSoundEventManager's ctor 0x00C11D00 builds with ??0CTimerHost 0x00C25B10 (its +0 PKCTimerManager, +0x14 module):
//   ~CSoundEventManager 0x00C13470 calls it on +0x7C4 right before operator delete (binding was ??1CPartA_00c13470@@QAE@XZ), and the
//   unreferenced pick-any ??_GCTimerHost@@QAEPAXI@Z 0x00C13590 calls it (the only two references). Not virtual (the class's +0 vtable
//   0x012B3FA0 is the timer manager's, with no ??_G slot of this class). Descriptive class (libpk has no PDB or RTTI), as the ctor 0x00C25B10.
// The chunk label "CGuiControlListBoxPane::Close" is propagated (0x00C2xxxx module); the class is named by address.
void __cdecl operator delete(void* block);         // 0x00BFE9BC

struct CInputObject_00c48290 {                    // the owned object (landed destructor @ 0x00C354A0)
    unsigned char _body[0xc];
    ~CInputObject_00c48290();                     // 0x00C354A0
};

struct PKCTimerManager {                           // +0 of the host, 0x14 bytes
    unsigned char _body[0x14];
    void InitiateShutdown();                       // 0x00C25A50 ?InitiateShutdown@PKCTimerManager@@QAEXXZ (its defining row)
};

class CTimerHost {                                 // 0x18 bytes (ctor 0x00C25B10)
public:
    PKCTimerManager         m_timers;              // +0x00
    CInputObject_00c48290* m_pModule;             // +0x14
    ~CTimerHost();
};

CTimerHost::~CTimerHost()
{
    m_timers.InitiateShutdown();
    CInputObject_00c48290* module = m_pModule;   // the pointer held in edi across the destroy chain
    if (module) {
        module->~CInputObject_00c48290();
        operator delete(module);
    }
    m_pModule = 0;
}
