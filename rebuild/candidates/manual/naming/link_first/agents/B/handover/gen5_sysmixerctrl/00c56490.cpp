#include "engine/CSalSysMixerCtrl.h"
// Leaf: ?DestVal_110@@YIXPAUT@@PAX@Z
struct T;
void __fastcall T_Base(T* self);
struct T { char pad[0x110]; CSalSysMixerCtrl sub; };
void __fastcall DestVal_110(T* self, void* /*edx*/)
{
    self->sub.Release();                    // 0x00C715D0
    T_Base(self);
}