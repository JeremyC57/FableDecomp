#ifndef FABLE_ENGINE_CBOSSDEF_H
#define FABLE_ENGINE_CBOSSDEF_H
#include "engine/CSubDefClassBase.h"
#include "stlport/fable_containers.h"
// Full original Ego_r0x2fa5b members; native three STLport vectors12 rather than16.
class CBossDef:public CSubDefClassBase {
public:
 virtual void Copy(const CDefClassBase*);
 virtual unsigned long GetSizeofClass();
 virtual void Transfer(CPersistContext&);
 static CDefClassBase* FABLE_FASTCALL Alloc();
 static CCharString FABLE_FASTCALL StatGetTypeName();
 std::vector<long> PhaseHealthPercent,Shots,TwinBladeMissesBeforeLunge;
 long TwinBladeStuckLoops;
 float TwinBladeTimeBeforeLunge;
#ifdef FABLE_RETAIL_CBOSSDEF_CTOR_DECL
    // Opt-in (agent DEF, 2026-12-06, row 0x004E0D4C CBossDef::Alloc): declaration only, no layout change. ??0CBossDef@@QAE@XZ (Ego_r.pdb + FableWin.pdb) is the
    // landed out-of-line default constructor 0x004DE8C2; Alloc reaches it by a tail `jmp` after operator new.
    // Ego_r.pdb and FableWin.pdb type records mark this default ctor compiler-generated (implicit in retail's class); it is declared
    // here, per the tailjmp recipe of the 2026-12-06 Alloc brief, so the factory calls the landed copy (ruling requested, agent DEF NOTES).
public:
    CBossDef();
#endif
};
FABLE_STATIC_ASSERT_AT(17, sizeof(CBossDef)==84);
#endif
