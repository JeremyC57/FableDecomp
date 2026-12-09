// CVtable_012b5860::CVtable_012b5860() -- base CBase_00c4cf20(), this vtable, then 1 members zeroed
// Leaf: ??0CVtable_012b5860@@QAE@XZ
// Vendor naming V2 (superseded by NFB24 run objctor: 0x00C4CF20 is ??0CCodaObject@@QAE@XZ); was: 0x00C4CF20 ??0CPooledNode@@QAE@XZ (was ??0CBase_00c4cf20@@QAE@XZ)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C3C590, oracle length 25 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; mov esi,ecx ; call CBase_00c4cf20::CBase_00c4cf20 ; mov dword ptr [esi],offset CVtable_012b5860::`vftable' ; mov [esi+0xc],0 ; mov eax,esi ; pop esi ; ret
// Default constructor: base CBase_00c4cf20() @ 0x00C4CF20, this class's vtable (0x012B5860, named
// through rtti-vtables.tsv), then the 1 consecutive dword members at +0xc..+0xc
// are zeroed. The vtable store comes BEFORE the stores only when the zeroed
// members belong to an embedded member object whose inline constructor is inlined here (a plain
// init list or body assignment sinks the vtable store below them). Member types are not recoverable from the
// body (any 4-byte scalar or pointer); `long` models them. One of 10 bodies.
// Base (NFB24 run objctor): the base constructor 0x00C4CF20 is ??0CCodaObject@@QAE@XZ on engine/CCodaObject.h (FABLE_RETAIL_CCODAOBJECT_CTOR; SDK 2.10
//   Object.obj, byte-identical COMDAT), in place of the row-local stand-in base. Calls-only port: this row's self is unchanged.
#define FABLE_RETAIL_CCODAOBJECT_CTOR
#include "engine/CCodaObject.h"

struct SZeroed {                        // the zeroed block is one embedded member object
    long m_00;                          // +0xc
    SZeroed() : m_00(0) { }           // inlined into every constructor that embeds it
};

struct CVtable_012b5860 : CCodaObject {
        SZeroed m_data;                        // +0xc
    virtual ~CVtable_012b5860();
    CVtable_012b5860();
};

CVtable_012b5860::CVtable_012b5860()
    : CCodaObject()
    , m_data()
{
}