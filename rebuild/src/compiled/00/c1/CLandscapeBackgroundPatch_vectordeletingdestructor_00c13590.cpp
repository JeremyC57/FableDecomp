// CTimerHost::`scalar deleting destructor'(unsigned int) -- the pick-any copy that `delete` of the non-virtual-dtor CTimerHost emits: ~CTimerHost (0x00C25C20), then operator delete when bit 0 is set
// Leaf: ??_GCTimerHost@@QAEPAXI@Z
// Name (run timer, 2026-12-09; was the __fastcall stand-in ?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z
//   calling CLandscapeBackgroundPatch_dtor_00c25c20): unreferenced in retail (no E8/E9 or absolute reference); its only callee is
//   ~CTimerHost 0x00C25C20. The deleting destructor VC7.1 emits for `delete` through a non-virtual destructor (0x00C09810 / 0x00C135B0
//   precedent); ~CSoundEventManager 0x00C13470 emits the same COMDAT (symeq: evidence/SYMEQ.txt). It lies next to 0x00C135B0
//   (??_GCAudioResources), in the ~CSoundEventManager compiland.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C13590, 30 bytes (`ret 4`).
class CTimerHost {                                 // 0x18 bytes (ctor 0x00C25B10)
public:
    unsigned char _body[0x18];
    ~CTimerHost();                                 // 0x00C25C20
};

void Kill_00c13590(CTimerHost* host)   // forces the scalar deleting destructor into the object; not part of the retail body
{
    delete host;
}
