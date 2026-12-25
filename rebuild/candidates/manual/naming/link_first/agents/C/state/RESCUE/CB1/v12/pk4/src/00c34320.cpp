// CQuadHolder::CQuadHolder() -- the position (0x00C20390), a cleared generation at +0x10, two float ranges (1..10 and 0..0) at +0x14 / +0x1c built out of line, cleared words at +0x24 / +0x28, four 1.0f factors at +0x2c..+0x38, two cleared shorts at +0x3c / +0x3e
// Leaf: ??0CQuadHolder@@QAE@XZ
// Name fix (PB1, kit PB1_TOKRESP_2): self respelt by token rename from ??0CEnginePrimitiveOcclusionManager@@QAE@XZ to
//   ??0COcclusion_00c21ba0@@QAE@XZ, the spelling the landed caller 0x00C21BA0 binds here. ??0CEnginePrimitiveOcclusionManager@@QAE@XZ is
//   proven at 0x00B2F760 (agree_pdb), so here it is a propagated label; no PDB or map name for this address: the cheaper edit takes the
//   caller-bound spelling. Rename-only: the object is bit-identical apart from the symbol name.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C34320, length 76 bytes.
// Callees: the base constructor @ 0x00C20390 (the manifest label "CNavigationLayer" is propagated), the range constructor @ 0x00C1BD20 twice (two floats: the
// label "CDateAndTime" is propagated; it stores the pair). Shape: no vtable store (`__declspec(novtable)`), 1.0f lives in ebx (pushed for the first range and stored four times), the zero register in edi
// (the second range's two arguments, the words and the shorts); the +0x10 store is scheduled between the first range's `lea ecx` and its call.
// Naming (kit C_PKTABLES_4, 2026-12-25): the self was ??0COcclusion_00c21ba0@@QAE@XZ, a name after the caller. The object is the member at +0x38 of CSoundEvent, and the shared
//   headers have it as CQuadHolder (libpk/CSoundPosition.h); its first member is the position, which has no class table, so the row needs no novtable class.
#define FABLE_RETAIL_CSOUNDEVENT_LAYOUT_PASS32
#define FABLE_RETAIL_LIBPK_SOUND_RANGES_PASS33
#include "libpk/CSoundPosition.h"

CQuadHolder::CQuadHolder()
    : Value(), m_mode(0), Distance(1.0f, 10.0f), Fade(0.0f, 0.0f), Reserved24(0), m_pan(0.0f), m_baseGain(1.0f), m_userGain(1.0f), m_basePitch(1.0f), m_userPitch(1.0f),
      Flags(0), Reserved3e(0)
{
}
