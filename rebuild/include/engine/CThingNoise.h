#ifdef FABLE_RETAIL_HEARING
#ifndef FABLE_ENGINE_CTHINGNOISE_H
#define FABLE_ENGINE_CTHINGNOISE_H
#include "engine/CThing.h"
// Layout: complete original Ego3e459/FW43716, no own fields; native152 from original base.
class CThingNoise:public CThing{
public:
 static CClass * FABLE_FASTCALL Alloc();
 static long FABLE_FASTCALL StatGetType(){return 14;}
 static CCharString FABLE_FASTCALL StatGetDefClassName();
 static bool FABLE_FASTCALL StatIsLocal();
 static unsigned long FABLE_FASTCALL StatGetTypeFlags();
 CThingNoise(const CThingNoise & p0);
 CThingNoise();
 virtual bool OnCreate();
 static CThingNoise * FABLE_FASTCALL Create(long p0, const C3DVector & p1, float p2);
 virtual bool DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo & p0);
 virtual bool WorldUpdate();
 void SetCreator(const CThing & p0);
private:
 bool ConstructFromParams(long p0, const C3DVector & p1);
public:
 virtual ~CThingNoise();
 CThingNoise & operator=(const CThingNoise & p0);
};
FABLE_STATIC_ASSERT(sizeof(CThingNoise)==152);
#endif
#else
#ifndef FABLE_ENGINE_CTHINGNOISE_H
#define FABLE_ENGINE_CTHINGNOISE_H
#include "engine/CThing.h"
// Retail opt-in (Codex pass 12): original PDB sole base and full native allocation.
// No own members; native allocation527380.
class CThingNoise:public CThing {
#ifdef FABLE_RETAIL_CTHINGNOISE_CTOR   // agent BEH8 (row 0x00527380 CThingNoise::Alloc): the default ctor 0x00838530 ??0CThingNoise@@QAE@XZ, user-declared public in Ego_r + FableWin type records (R1); declaration only
public: CThingNoise();
private:
#endif
#ifdef FABLE_RETAIL_CTHINGNOISE_OVERRIDES   // agent BEH23 (the 0x004C9030 unit, ctor row 0x00838530): the CThing virtuals ??_7CThingNoise 0x01272EE4 overrides
// (slots 8 / 19 / 36), Ego_r.pdb 0x0082C350 / 0x0082C370 / 0x0082C360 + FableWin.pdb 0x02802980 / 0x02802AF0 / 0x02802AD0, public virtual. No ~CThingNoise: neither PDB names one and
// retail's ??_GCThingNoise 0x00838740 calls ~CThing 0x004C8310 directly (implicit destructor). Declarations only, no layout change (the slots exist in CThing).
public:
    virtual bool OnCreate();                                                             // slot 8  0x00838550
    virtual bool WorldUpdate();                                                          // slot 19 0x00838570
    virtual bool DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo & p0);  // slot 36 0x00838560
private:
#endif
#ifdef FABLE_RETAIL_CTHINGNOISE_CONSTRUCTFROMPARAMS   // agent BEH24 (row 0x008385B0 CThingNoise::Create): Ego_r.pdb 0x0082C380 + FableWin.pdb 0x02802430
// ?ConstructFromParams@CThingNoise@@AAE_NJABVC3DVector@@@Z (private; retail out of line at 0x00838580, inlined into Create 0x008385B0 in the same TU).
// Create itself is declared by FABLE_RETAIL_CTCSHOTDEFINITIONBASE_COLLISION below. Declaration only, no layout change.
private:
    bool ConstructFromParams(long defIndex, const C3DVector& position);     // 0x00838580
#endif
#ifdef FABLE_RETAIL_CTCSHOTDEFINITIONBASE_COLLISION
// Evidence: both original PDB types and donor026fd4f0; native007c1000 accesses.
public:
static CThingNoise* FABLE_FASTCALL Create(long,const C3DVector&,float);void SetCreator(const CThing&);
#endif

public: static CClass* __fastcall Alloc();
};
FABLE_STATIC_ASSERT_AT(43, sizeof(CThingNoise)==0x98);
#endif

#endif
