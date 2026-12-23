// CSemaphore::Wait(unsigned long timeout) -- wait on the wrapped Win32 semaphore; 1 when the wait timed out
// Leaf: ?Wait@CSemaphore@@QAEJK@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C36150, 27 bytes, thiscall `ret 4`.
// Identity: the call goes through IAT 0x0143FEAC = KERNEL32 WaitForSingleObject (bound __imp__WaitForSingleObject@8); 0x102 is
//   WAIT_TIMEOUT. `this` holds the handle at +0: the only caller 0x00C2A2A0 passes its member at +4, which the thread constructor
//   0x00C2A230 builds with the landed CSemaphore constructor 0x00C36120; destructor 0x00C36140 and Release 0x00C36170 are next to it.
//   The method name is descriptive (libpk, no PDB).
// Label correction: the landed row was StrPtr::operator!= over a function pointer variable `g_cmp`; that address is the import slot.
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* handle, unsigned long milliseconds);   // IAT 0x0143FEAC

struct CSemaphore {
    void* m_handle;                                              // +0x00
    long Wait(unsigned long timeout);
};

long CSemaphore::Wait(unsigned long timeout)
{
    return WaitForSingleObject(m_handle, timeout) == 0x102;      // WAIT_TIMEOUT
}