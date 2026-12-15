// CMessageBase::CMessageBase() -- base CBase() then this class's vtable
// Leaf: ??0CMessageBase@NTCMessages@@QAE@XZ
// Naming (PLAN3 kit V01): the class is NTCMessages::CMessageBase (RTTI .?AVCMessageBase@NTCMessages@@ at vtable 0x012398F8; Ego_r.pdb / FableWin.pdb
//   ??0CMessageBase@NTCMessages@@QAE@XZ and ??_7CMessageBase@NTCMessages@@6B@); was the global-scope stand-in CMessageBase.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004C6FB0, oracle length 18 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; mov esi,ecx ; call CBaseClass::CBaseClass ; mov dword ptr [esi],offset CMessageBase::`vftable' ; mov eax,esi ; pop esi ; ret
// Default constructor of a polymorphic class with no members of its own to initialise: the base
// constructor @ 0x0099A2D0 runs, then the compiler stores this class's vtable (0x012398F8
// -- named through rebuild/manifest/rtti-vtables.tsv) and returns `this`. One of 57
// bodies of this shape.
#include "engine/CBaseClass.h"                         // CBaseClass() 0x0099A2D0, ~CBaseClass 0x0099A2E0 (slot 0), implicit copy

namespace NTCMessages {
struct CMessageBase : CBaseClass {
    virtual void v00();                    // this class has its own vtable
    CMessageBase();
};
}

NTCMessages::CMessageBase::CMessageBase()
    : CBaseClass()
{
}