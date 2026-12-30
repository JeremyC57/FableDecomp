// Leaf: ??0SOpenArgs@@QAE@ABU0@@Z
// SOpenArgs::SOpenArgs(const SOpenArgs&) -- written by the compiler: four words copied, the name by PKCWideString's copy constructor 0x00C16900 (call at 0x00C48799).
//   A copy constructor and not operator=: 0x00C16900 writes 0 to both words of its object before it reads anything, under an exception frame, so its object is raw storage; the
//   assignment of the name is 0x00C16950, which SDecoderMessage::operator= 0x00C49100 calls. The only call, 0x00C48ED2 in Pop, passes the hidden return slot + 4.
// Naming (R1, 2026-12-24): the self was ??4SCreatureRecord_00c48770@@QAEAAU0@ABU0@@Z.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C48770, length 59 bytes.
#include "libpk/CASyncDecoder.h"
#include <new>
namespace {
void CopyArgs(void* where, const SOpenArgs& other)   // Fidelity: scaffolding, not retail; its use makes the compiler write the implicit copy constructor
{
    new (where) SOpenArgs(other);
}
}
