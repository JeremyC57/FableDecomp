// CSalSw2DVoice::~CSalSw2DVoice() -- the implicit destructor of the software 2D voice: the member m_FrameBuffer (+0x1F0, a CSalSwBuffer)
//   is destroyed in line (vptr back to ??_7CCodaObjectBase@@6B@), then the base destructor
// Leaf: ??1CSalSw2DVoice@@UAE@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C3F630, 15 bytes:
//   mov dword ptr [ecx+1F0h],offset ??_7CCodaObjectBase@@6B@ ; jmp ??1CSalSwBaseVoice@@UAE@XZ (0x00C3F490)
// Retail references: the call in ??_ECSalSw2DVoice 0x00C3F6ED and the ??_M argument there; CSalPlatform::CreateSwVoices 0x00C3F800
//   already binds the address under this name.
// Name: best-evidence, slot-position (SDK 2.10 fork; body differs). The destructor the 2D voice's deleting destructor (slot 0 of
//   0x012B5D70) calls. The SDK release objects carry no out-of-line ??1CSalSw2DVoice (it is expanded in ??_G there). The body does
//   not store the class's own vftable first, so it is the implicit member, not a declared one (R-NFB26-2). No PDB set names it. Was the
//   stand-in free function ?Dtor@@YIXPAX@Z (NFB27 run u2b).
// An implicit member has no source of its own: it is produced by the translation unit of ??_ECSalSw2DVoice 0x00C3F6B0, included below.
#include "../src/compiled/00/c3/CUnprovenObject00c3f6b0_vectordeletingdestructor_00c3f6b0.cpp"
