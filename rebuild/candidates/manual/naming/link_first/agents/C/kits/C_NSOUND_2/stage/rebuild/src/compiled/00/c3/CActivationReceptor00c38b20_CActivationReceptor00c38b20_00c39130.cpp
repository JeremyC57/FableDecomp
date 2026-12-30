// CInstance::CInstance() -- EH-framed default constructor of the 0x180-byte libpk element that the owner at 0x00C2D2F0 builds twice with __ehvec_ctor: five head+entry parts (+0x00 base, +0x2C, +0x60, +0x94, +0xCC), the state word +0xF8 = 0, the +0xFC registry, the +0x138 interpolated float (0, 0), then the -1 / 0 / 1.0f tail words
// Leaf: ??0CInstance@@QAE@XZ
// Naming (kit C_PKTABLES_7, 2026-12-25): the self was ??0CActivationReceptor_00c38b20@@QAE@XZ.
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C39130, 265 bytes, thiscall, plain `ret`, C++ EH frame (handler 0x01214B17).
// Caller: only as data: 0x00C2D326 pushes it (with the destructor 0x00C38B20, count 2, size 0x180) for the eh-vector
//   constructor of the owner's +0x18 array. Its destructor 0x00C38B20 is landed under this class name
//   (CInstance, descriptive: libpk has no PDB/RTTI; the manifest's "CTCTavernGameSpotTheAddition_
//   Constructor" is propagated junk).
// Layout (from this body and the landed destructor's state order 6..0): each part is a polymorphic 12/20/24-byte head
//   MEMBER (no part vtable store: a head base would give each part its own vptr store) with a trivial destructor (its
//   out-of-line constructor stores the head vtable) followed by a 0x20-byte entry built
//   from (part, 1); a part's own destructor (0x00C39BA0 / BF0 / C40 / C90 / CE0) only destroys the entry, so a part is
//   ONE EH state: base 0 (head 0x00C39D30 + entry 0x00C39290), +0x2C 1 (0x00C39F10 + entry at +0x14 0x00C39450), +0x60 2
//   (0x00C3A110 + 0x00C39610), +0x94 3 (0x00C3A310 + entry at +0x18 0x00C397D0), +0xCC 4 (0x00C3A520 + 0x00C39990),
//   registry +0xFC 5 (0x00C48640); the +0x138 CInterpolatedFloat(0, 0) 0x00C3A970 is last (nothing after it can throw).
// Channel names describe the five mailbox roles in the CInstance stream state machine at 00c38d60.
// Shape: the parts are base / members in address order with inline constructors `: m_entry(reinterpret_cast<CMessageQueue*>(this), 1) {}`; the
//   state word is a mem-initializer (stored between the +0xCC part and the registry), the tail words are body stores
//   in retail order (the three -1 words, the sink pointer, the 1.0f).
#include "libpk/CInstance.h"

CInstance::CInstance()
    : m_state(0), m_138(0.0f, 0.0f)
{
    m_length = -1;
    m_position = -1;
    m_loopCount = -1;
    m_pFrameStreamer = 0;
    m_scale = 1.0f;
}
