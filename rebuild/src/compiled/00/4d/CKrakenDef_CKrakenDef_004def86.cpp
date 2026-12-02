// CKrakenDef::CKrakenDef() -- the default constructor of the header class: the out-of-line CSubDefClassBase() 0x0044C0C0, this class's
//   vftable 0x01241B2C, then the members default-constructed: TentacleDefIndex (+0x6C, the STLport vector's three zero stores; the float / long members +0x28..+0x68 and +0x78 stay unset)
// Leaf: ??0CKrakenDef@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004DEF86, thiscall. Identity: stores vtable 0x01241B2C, RTTI .?AVCKrakenDef@@ : CSubDefClassBase;
//   Ego_r.pdb / FableWin.pdb ??0CKrakenDef@@QAE@XZ.
// Port (wfh5 F-WH4-DEFS-5; unit with the scalar deleting destructor 0x004E13C3): the constructor engine/CKrakenDef.h declares,
//   defined here with an empty body (the header already declares Transfer / Copy / GetSizeofClass); the destructor is the
//   implicit one under FABLE_RETAIL_CKRAKENDEF_IMPLICIT_DTOR (as in the destructor row 0x004E13DF). This TU also emits the class's
//   vftable and ??_GCKrakenDef@@UAEPAXI@Z, which is the row 0x004E13C3 (an include of this file, the Option S thin-row pattern of 0x0044F65A).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CKRAKENDEF_IMPLICIT_DTOR
#include "fable_string.h"
#include "engine/CKrakenDef.h"
#pragma optimize("s",on)
// (the pragma follows the includes, F519-3: the header inline copies this TU emits keep the default optimisation)
CKrakenDef::CKrakenDef()
{
}
