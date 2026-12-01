#pragma optimize("s", on)
// Leaf: ?CEngineLightingManager_UpdateShadowScene@@YIXPAVCEngineLightingManager@@PAXPAUVec12@@@Z
#pragma optimize("y", off)
// NF571 (2026-12-01; one-binder closure): the case-3 callee 0x00993FD0 is CDataOutputStream::Write3DVector(const C3DVector&)
//   (Ego_r.pdb / FableWin.pdb ?Write3DVector@CDataOutputStream@@QAEXABVC3DVector@@@Z, the target's self, declared by the shared
//   engine/CDataOutputStream.h), called on the stream pointer at +0x28 with the vector's address pushed (thiscall: ecx = stream, the
//   reference on the stack; the free __fastcall LM_Handle3(void*, PBox) pushed the same pointer). Was ?LM_Handle3@@YIXPAXUPBox@@@Z.
#include "engine/CDataOutputStream.h"
struct Vec12 { int a, b, c; };

class CEngineLightingManager { public:
    char pad[0x18];
    int mode;        // +0x18
    char pad2[0x24-0x18-4];
    void* obj24;     // +0x24
    void* obj28;     // +0x28
};

extern void __stdcall Prof_Enter(const char* tag);
extern Vec12 __fastcall LM_Handle2(void* self24);          // __fastcall(ecx=obj24), returns Vec12 by value

void __fastcall CEngineLightingManager_UpdateShadowScene(CEngineLightingManager* self, void* edx, Vec12* param)
{
    Prof_Enter("");
    switch (self->mode) {
    case 2:
        *param = LM_Handle2(self->obj24);
        break;
    case 3:
        ((CDataOutputStream*)self->obj28)->Write3DVector(*(const C3DVector*)param);
        break;
    }
}
