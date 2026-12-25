#ifndef FABLE_ENGINE_CTCANIMATIONBASE_H
#define FABLE_ENGINE_CTCANIMATIONBASE_H
#include "engine/CTCBase.h"
#include "engine/ETCInterfaceType.h"
#include "fable_compiler.h"
// Original empty12-byte derived base, both PDBs and native interface90 tests.
class C3DAnimationBlendState;
class CTCAnimationBase : public CTCBase {
public:
 static ETCInterfaceType FABLE_FASTCALL StatGetInterfaceType(){return TCI_ANIMATION;}
 virtual ETCInterfaceType GetInterfaceType()const;
 virtual void GetInterpolatedMeshAnim(C3DAnimationBlendState&,float)const=0;
 virtual void GetMeshAnims(C3DAnimationBlendState&,C3DAnimationBlendState&)const=0;
 virtual bool AnimsCanBeIgnored()const;
#ifdef FABLE_RETAIL_CTCANIMATIONBASE_CONSTRUCT
 // Off by default. Ego_r.pdb / FableWin.pdb ??0CTCAnimationBase@@QAE@AAVCThing@@@Z, in line in Fable.exe (0x0070B3F0 calls CTCBase's constructor
 // 0x00686800 itself). The destructor is the compiler's own: 0x0070B5B0 calls ~CTCBase 0x00686830 and stores no table of this class.
 CTCAnimationBase(CThing& parent_thing) : CTCBase(parent_thing) { }
#else
 virtual ~CTCAnimationBase();
#endif
};
FABLE_STATIC_ASSERT_AT(17, sizeof(CTCAnimationBase)==12);
#endif
