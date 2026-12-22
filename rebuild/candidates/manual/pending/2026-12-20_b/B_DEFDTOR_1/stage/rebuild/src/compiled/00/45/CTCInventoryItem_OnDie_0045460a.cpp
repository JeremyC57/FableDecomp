// CDegradableDef::~CDegradableDef() -- the compiler-generated destructor: Degradations (+0x30) is freed, the vftable store is the inline ~CDefPointeeBase of the base, then the base destructor
// Leaf: ??1CDegradableDef@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0045460A, thiscall; size-optimised def TU
// Identity: its only caller is the scalar deleting destructor 0x004545EE, slot 0 of vtable 0x01232D1C (RTTI .?AVCDegradableDef@@); Ego_r.pdb and FableWin.pdb
//   both hold ??1CDegradableDef@@UAE@XZ, flagged compiler-generated. Retail stores no vftable of the class.
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CDegradableDef.h"
#pragma optimize("s",on)
// (the pragma follows the includes: the header inline copies this TU emits keep the default optimisation)

// Emission harness (not a retail function): a qualified call makes VC7.1 emit the implicit destructor's COMDAT.
void DestroyCDegradableDef(CDegradableDef* def)
{
    def->CDegradableDef::~CDegradableDef();
}
