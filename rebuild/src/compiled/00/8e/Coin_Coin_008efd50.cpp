// Coin::~Coin() -- the implicit destructor: the Thing pointer, then the Mass base
// Leaf: ??1Coin@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008EFD50, 19 bytes, thiscall, `ret`.
// Identity: FableWin.pdb ??1Coin@@UAE@XZ.
// Compiler-generated (EXTRA_RULES, 2026-12-19): 1. Ego_r.pdb and FableWin.pdb flag ~Coin as compiler-generated and ~Mass as declared;
//   2. the 19 bytes destroy the CIntelligentPointer at +0x25 and store the vtable of the base Mass, 0x01288230, and none of Coin's own;
//   3. the implicit destructor of engine/Coin.h gives these bytes; 4. the name is in FableWin.pdb.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_MASS_INLINE_DTOR_PASS26
#define FABLE_RETAIL_COIN_OWNER_TYPE_PASS26
#include "engine/Coin.h"

// Emission harness (not a retail function): the class declares no destructor; a qualified call makes VC7.1 emit the implicit
// destructor's COMDAT.
void DestroyCoin(Coin* coin)
{
    coin->Coin::~Coin();
}
