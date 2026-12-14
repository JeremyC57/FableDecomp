// Leaf: ??0CAnimInit@@QAE@EKJW4EAnimUpdateMode@@_NKJ@Z
// Flags: /O2 /Oy /W3
// FableWin 01D8BC30. Existing shared size body resolves the NF184 port.
#define FABLE_RETAIL_CANIMINIT_CTORS
#define FABLE_RETAIL_CANIMINIT_CTOR_SIZE_BODY
#include "engine/CAnimInit.h"

// Fidelity: scaffolding, not retail. Constructors cannot be named by address.
// A TU-private construction keeps the shared inline copy available to LINK.
namespace {
CAnimInit MakeInit(unsigned char type,unsigned long typeFlags,long anim,EAnimUpdateMode mode,
                   bool looping,unsigned long flags,long priority)
{
    return CAnimInit(type,typeFlags,anim,mode,looping,flags,priority);
}
}
