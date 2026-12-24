// 006ac910 CThingPlayerCreature::Create (catalog: Create; the row's own progress strings name it)
// Flags: /O2 /Oy /W3 /Gr
// Leaf: ?Create@CThingPlayerCreature@@SIPAV1@JABVC3DVector@@JABVCThingPlayerCreatureInit@@@Z
#include "fable_compiler.h"
#include <new>
// PLAN3 N1 round 4 (kit N1_TCP): the physics parameters are the shared classes (was the NFactory006ac910 stand-in view with a
//   namespace-local C3DVector / CRightHandedSet / CBaseClass). Ego_r / FableWin: ~CTCParamsPhysicsBase is compiler-generated, so the
//   temporary's destruction calls ~CBaseClassNonCopyable 0x0099A300 directly; the default CRightHandedSet is the identity axes (Up
//   (0,0,1), Forward (0,1,0)); the params ctor is the out-of-line 0x006A06E0.
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CRIGHTHANDEDSET_DEFAULT_IDENTITY
#define FABLE_RETAIL_CRIGHTHANDEDSET_RIGHT_COMPONENTS      // GetRight in components (no C3DVector operator^ here; unused)
#include "engine/CTCParamsPhysicsBase.h"
namespace NFactory006ac910 {
struct Physics {virtual void v0()=0;virtual void v1()=0;virtual void v2()=0;virtual void Set(const ::CTCParamsPhysicsBase&)=0;};
} // (hoisted to global scope: naming wave 22, the PDB CCharString)
class CCharString { public:void* data;CCharString(const char*,long=-1);~CCharString();};
// Naming (NF438 gen, 2026-11-25): callee-only rebind of this row's calls to their PDB spellings (T1 tracker; the target
//   self rows' Leaf / PDB name sets), through a bodiless declaration (no layout; rulings r2/r3):
//   0x004C9CA0 ?DoActivationSequence@CThing@@QAE_NXZ (was ?DoActivationSequence@CThingPlayerCreature@NFactory006ac910@@QAE_NXZ)
// Naming (NF481 gen): 0x009E9F40 ?DisplayProgress@NProgressDisplay@@YIXABVCCharString@@M_N1@Z (was ?DisplayProgress@NFactory006ac910@@YIXABVCCharString@@_NMH@Z, FREE; NF485: arguments in the PDB order, float then bool)
namespace NProgressDisplay { void __fastcall DisplayProgress(CCharString const &, float, bool, bool); }  // NF481: PDB declaration (bodiless, r3)
namespace NFactory006ac910 {
void __fastcall DisplayProgress(const CCharString&,bool,float,int);
struct Extra {void Set(void*);};struct Handle {virtual void v0()=0;virtual void* Get()=0;};
}
// Naming (NF570, 2026-12-01): self and three callees onto their PDB spellings (engine/CThing.h / CThingPlayerCreature.h declare
//   them under opt-ins; row-local model, the factory class leaves the NFactory006ac910 stand-in scope):
//   self 0x006AC910 ?Create@CThingPlayerCreature@@SIPAV1@JABVC3DVector@@JABVCThingPlayerCreatureInit@@@Z
//     (was ?Create@CThingPlayerCreature@NFactory006ac910@@SIPAU12@HABUC3DVector@2@HH@Z)
//   0x004C7380 ??2CThing@@KIPAXI_N@Z, CThing's protected static operator new(size_t, bool), reached as `new (false) CThingPlayerCreature`
//     (was ?Allocate@NFactory006ac910@@YIPAXI_N@Z); the model is the retail 0x208 bytes so the pushed size is unchanged
//   0x0052AB20 ??0CThingPlayerCreature@@QAE@XZ (was ??0CThingPlayerCreature@NFactory006ac910@@QAE@XZ)
//   0x006A9DD0 ?ConstructFromParams@CThingPlayerCreature@@IAE_NJABVC3DVector@@JABVCThingPlayerCreatureInit@@@Z (protected; was
//     ?ConstructFromParams@CThingPlayerCreature@NFactory006ac910@@QAE_NHABUC3DVector@2@HH@Z): the init record is passed through
//   The position is the shared engine/C3DVector.h class; the physics parameters stay the stand-in view (its constructor's spelling
//   and CBaseClass's are unchanged), reached through the same address.
#include "engine/C3DVector.h"
class CThingPlayerCreatureInit;
class CThing { public: bool DoActivationSequence(); protected: static void* __fastcall operator new(unsigned int size, bool flag); };
class CThingPlayerCreature : public CThing { public:
    char prefix[96]; NFactory006ac910::Physics* physics; char gap[108]; NFactory006ac910::Extra extra; char tail[0x208 - 0xd1];
    CThingPlayerCreature();                                                                     // 0x0052AB20
    static CThingPlayerCreature* __fastcall Create(long defIndex, const C3DVector& position, long playerNumber, const CThingPlayerCreatureInit& init);
protected:
    bool ConstructFromParams(long defIndex, const C3DVector& position, long playerNumber, const CThingPlayerCreatureInit& init);   // 0x006A9DD0
};
CThingPlayerCreature* __fastcall CThingPlayerCreature::Create(long a,const C3DVector& position,long b,const CThingPlayerCreatureInit& c){CThingPlayerCreature* result=0;CThingPlayerCreature* p=new(false)CThingPlayerCreature;if(p&&p->ConstructFromParams(a,position,b,c)){NProgressDisplay::DisplayProgress("CThingPlayerCreature::Create 1",-1.0f,false,false);NFactory006ac910::Physics* physics=p->physics;physics->Set(::CTCParamsPhysicsBase(position,::CRightHandedSet()));if(reinterpret_cast<CThing*>(p)->DoActivationSequence())result=p;NProgressDisplay::DisplayProgress("CThingPlayerCreature::Create 2",-1.0f,false,false);}return result;}
