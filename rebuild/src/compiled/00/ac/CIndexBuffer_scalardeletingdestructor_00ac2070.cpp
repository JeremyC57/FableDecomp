// CIndexBuffer::`scalar deleting destructor'(unsigned int flags) -- this class's vtable (0x0129EF2C), the buffer released (0x00AC1EE0), the CMovableResource base's inline destructor stores its vtable (0x0129B860), then free for flag bit 0
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AC2070, length 48 bytes.
// Leaf: ??_GCIndexBuffer@@UAEPAXI@Z
// The chunk label is propagated; the vtable (0x0129EF2C) names the class. Shape: the vtable store, the members, `test byte ptr [esp+8],1`, `ret 4`.
#define FABLE_RETAIL_CINDEXBUFFER
#include "engine/CIndexBuffer.h"

namespace {
void DestroyOne(CIndexBuffer* buffer) { buffer->CIndexBuffer::~CIndexBuffer(); }   // Fidelity: scaffolding, not retail; the expanded destructor names the class table, so this unit writes it and ??_G
}
