// __fastcall this=ecx, flags=stack. base /O2 /Oy (no pragma). family len30 x22 (template 00412b00)
// Leaf: ?VecDel@T@@QAEPAXI@Z
// Binder port (run e4c0, agent NFB20 2026-12-09, R-NFB19-2): the destructor call 0x00C3E4C0 is spelt ??1CSalSwBuffer@@UAE@XZ (was the
//   stand-in ?Dtor_00c3e4c0@T@@QAEXXZ), a qualified non-virtual call through engine/CSalSwBuffer.h. The row is really
//   ??_GCSalSwBuffer@@UAEPAXI@Z (vtable 0x012B8FC4 slot 0); its self stays the stand-in in this run (R-NFB19-2 plan).
#include "engine/CSalSwBuffer.h"
struct T { void* VecDel(unsigned flags); };
void __cdecl AudioFree(void* block);            // 0x00C3C370 (audio free; retail calls it here, not operator delete)
void* T::VecDel(unsigned flags) {
    reinterpret_cast<CSalSwBuffer*>(this)->CSalSwBuffer::~CSalSwBuffer();
    if (flags & 1) AudioFree(this);
    return this;
}
