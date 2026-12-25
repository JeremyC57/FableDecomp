// CSoundReceiverLH::CSoundReceiverLH(void* owner) -- base CBase(), own vtable, embedded receiver state (unit volume), an up vector (0,1,0), the owner
// Leaf: ??0CSoundReceiverLH@@QAE@PAVCSoundManagerLH@@@Z
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AAD020, length 50 bytes.
// Callees: CBaseClass::CBaseClass @ 0x0099A2D0. This class's vtable is 0x0129E76C (rtti-vtables.tsv:
// CSoundReceiverLH). Members +0x04..+0x0c are left uninitialised. The vtable store precedes the
// state stores, so they belong to embedded members with inline constructors; the retail store
// order (+0x10, +0x14, +0x18=1.0, +0x1c=0, +0x24=0, +0x20=1.0) is two objects: a three-member
// state {sound, channel, volume 1.0f} at +0x10 and a C3DVector(0, 1, 0) at +0x1c -- one flat
// object groups the two 1.0f stores together. The 1.0f values travel in an integer register
// (0x3F800000 in ecx) as VC7.1 emits float-constant stores; the owner is assigned in the body.
// Naming (kit C_SOUNDMGR_1, 2026-12-25): the argument is the sound manager (CSoundManagerLH 0x00A3EF00 passes itself). The self was ??0CSoundReceiverLH@@QAE@PAX@Z.
#define FABLE_RETAIL_CASOUNDRECEIVER_CTOR_DECL
#include "engine/CSoundReceiverLH.h"

CASoundReceiver::CASoundReceiver()                                   // 0x00AACF40
{
}

CSoundReceiverLH::CSoundReceiverLH(CSoundManagerLH* manager)
    : Up(0.0f, 0.0f, 1.0f)
    , Forward(0.0f, 1.0f, 0.0f)
{
    Manager = manager;
}
