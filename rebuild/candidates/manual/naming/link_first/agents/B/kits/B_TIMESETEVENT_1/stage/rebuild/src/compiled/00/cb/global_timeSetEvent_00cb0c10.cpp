// CompatibleTimeSetEvent(UINT uDelay, UINT uResolution, LPTIMECALLBACK lpTimeProc, DWORD_PTR dwUser, UINT fuEvent) -- DirectShow BaseClasses
//   wxutil.cpp: forward to timeSetEvent (the WINVER >= 0x0501 block that adds TIME_KILL_SYNCHRONOUS is not in retail's build)
// Leaf: ?CompatibleTimeSetEvent@@YGIIIP6GXIIKKK@ZKI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CB0C10, 6 bytes: jmp dword ptr [0x014404A4] (WINMM.dll!timeSetEvent), a tail jump.
// Name: DirectX SDK (summer 2004) BaseClasses/wxutil.cpp + wxutil.h. The only caller, CBaseRenderer::SendEndOfStream 0x00CA6F90, is
//   renbase.cpp, which calls CompatibleTimeSetEvent at that place. The row stood as the linker's import thunk of timeSetEvent; that thunk is
//   0x00F3FE0A, in the linker's run of thunks, and a symbol has one definition. This one is padded with int3 to 16 bytes among the other
//   wxutil.cpp functions (0x00CB0160 .. 0x00CB0E90).
typedef void (__stdcall* LPTIMECALLBACK)(unsigned int, unsigned int, unsigned long, unsigned long, unsigned long);
extern "C" __declspec(dllimport) unsigned int __stdcall timeSetEvent(unsigned int uDelay, unsigned int uResolution, LPTIMECALLBACK lpTimeProc,
                                                                     unsigned long dwUser, unsigned int fuEvent);   // IAT 0x014404A4

unsigned int __stdcall CompatibleTimeSetEvent(unsigned int uDelay, unsigned int uResolution, LPTIMECALLBACK lpTimeProc, unsigned long dwUser,
                                              unsigned int fuEvent)
{
    return timeSetEvent(uDelay, uResolution, lpTimeProc, dwUser, fuEvent);
}
