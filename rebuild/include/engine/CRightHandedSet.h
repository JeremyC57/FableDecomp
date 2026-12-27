#ifndef FABLE_ENGINE_CRIGHTHANDEDSET_H
#define FABLE_ENGINE_CRIGHTHANDEDSET_H
#include "engine/C3DVector.h"
// Ego_r original class0x9f08: protected Up+0,Forward+12,size24.
// Native CThingCreatureBase::OnHit gets GetRHSet then reads Forward at+12.
#ifndef FABLE_RETAIL_CRIGHTHANDEDSET
#ifdef FABLE_RETAIL_AI_CREATURE_ONHIT_PASS29
class CRightHandedSet { protected: C3DVector Up,Forward; public: CRightHandedSet(const CRightHandedSet&); const C3DVector& GetForward() const { return Forward; } };
#else
class CRightHandedSet { protected: C3DVector Up,Forward; public: const C3DVector& GetForward() const { return Forward; } };
#endif
#else
// Retail opt-in (chunk 734, row 0x004A1CB0): Ego_r.pdb / FableWin.pdb ?GetUp@CRightHandedSet@@QBEABVC3DVector@@XZ (inline) and
// ?GetRight@CRightHandedSet@@QBE?AVC3DVector@@XZ, out of line at 0x0049CE00 (landed: Forward x Up) and expanded in
// PreparePrimitivesForEngine (0x004A1D95..0x004A1E01). FableWin.pdb: GetRight (0x01B409F0) is followed by ??TC3DVector (0x01B40A20).
class CRightHandedSet { protected: C3DVector Up,Forward; public: const C3DVector& GetForward() const { return Forward; }
#ifdef FABLE_RETAIL_PREDICTIVE_RHS_COPY_PASS26
    // FableWin 018C4620 constructs Up, then Forward, from the same two source members.
    CRightHandedSet(const CRightHandedSet& other) : Up(other.Up), Forward(other.Forward) {}
#endif
// LF10 opt-in FABLE_RETAIL_CRIGHTHANDEDSET_CALLED_COPY (kit LF10_RHSCOPY_1, R4b, row 0x007BD2D1): retail calls the copy constructor out of line
// (0x0049CF80, the pick-any home); a size / frame-pointer unit that would emit a differing compiler-generated copy declares it instead.
#if (defined(FABLE_RETAIL_ACTION_EVENT_SHOT_PASS30) || defined(FABLE_RETAIL_ACTION_EVENT_PARTICLE_PASS32) || defined(FABLE_RETAIL_CRIGHTHANDEDSET_CALLED_COPY)) && !defined(FABLE_RETAIL_PREDICTIVE_RHS_COPY_PASS26)
    CRightHandedSet(const CRightHandedSet&);    // 0x0049CF80
#endif
    const C3DVector& GetUp() const { return Up; }
#if defined(FABLE_RETAIL_CRIGHTHANDEDSET_RIGHT_COMPONENTS_GROUPED)
    // Retail opt-in (chunk F1, row 0x00BC2480 CEngineInternalPrimitiveParticleMesh::Update): the component form with all three
    // differences grouped; retail multiplies every Up component loaded first by the Forward one (0x00BC24D5..0x00BC24FD, `fld [eax+24h] ;
    // fmul [eax+34h]` for the last product). Same arithmetic as the other two spellings.
    C3DVector GetRight()const{return C3DVector((Forward.Y*Up.Z-Forward.Z*Up.Y),(Forward.Z*Up.X-Forward.X*Up.Z),(Forward.X*Up.Y-Forward.Y*Up.X));}
#elif defined(FABLE_RETAIL_CRIGHTHANDEDSET_GETRIGHT_OUTOFLINE)
    // Retail opt-in (w22 agent2002, row 0x007D8570 CTCTavernGameSpotTheAddition::ProcessInput): that TU calls the out-of-line
    // copy 0x0049CE00 (`lea ecx,[esi+14Dh] ; push eax ; call 0x0049CE00` at 0x007D8640) instead of expanding it. Declaration only.
    C3DVector GetRight() const;                                          // 0x0049CE00 ?GetRight@CRightHandedSet@@QBE?AVC3DVector@@XZ
#elif defined(FABLE_RETAIL_CRIGHTHANDEDSET_RIGHT_COMPONENTS)
    C3DVector GetRight()const{return C3DVector((Forward.Y*Up.Z-Forward.Z*Up.Y),(Forward.Z*Up.X-Forward.X*Up.Z),Forward.X*Up.Y-Forward.Y*Up.X);}
#else
    C3DVector GetRight() const { return Forward ^ Up; }
#endif
#ifdef FABLE_RETAIL_CRIGHTHANDEDSET_GETANGLEXZ
    // Retail opt-in (Codex 2026-11-09): Ego_r 00b8b690 / FableWin 031e1ca0,
    // native member callers 00723753 and 007599b3.
    float GetAngleXZ() const;
#endif
#ifdef FABLE_RETAIL_CRIGHTHANDEDSET_PASS22_INTERPOLATE
    CRightHandedSet Interpolate(const CRightHandedSet&,float)const;
#endif
    // Chunk 739 (row 0x00B0CAD0): FableWin.pdb ?SetForward@CRightHandedSet@@QAEXABVC3DVector@@@Z / ?SetUp@...@QAEXABVC3DVector@@@Z
    // (inline) and ?MakePerpendicular@CRightHandedSet@@QAEXXZ (out of line at 0x00A22E10, landed users 0x00B9DFC0 / 0x00BD2BC0).
#ifdef FABLE_RETAIL_CRIGHTHANDEDSET_SETIDENTITY   // opt-in (account C, 2026-12-27, rows 0x00AF07A0 and 0x00AF0380): declaration only; FableWin.pdb, particle_emitter.obj
    void SetIdentity();                                                  // 0x00AF07A0
#endif
#ifdef FABLE_RETAIL_CRIGHTHANDEDSET_SET
    CRightHandedSet(){}
    void Set(const C3DVector& up,const C3DVector& forward){Up=up;Forward=forward;}
#endif
#ifdef FABLE_RETAIL_CQUATERNION_PARTICLE_UPDATE
    // Both PDB names and donor01D0D780 prove signature, up then forward copies.
    void Init(const C3DVector& up,const C3DVector& forward){Up=up;Forward=forward;}
#endif
#ifdef FABLE_RETAIL_CRIGHTHANDEDSET_INIT
    // Retail opt-in (w22 agent2057 scout, row 0x007CACB0 CTCHeroReceiveItems::GlobalUpdate): Ego_r.pdb 0x004BF6E0 / FableWin.pdb
    // 0x01D0D780 ?Init@CRightHandedSet@@QAEXABVC3DVector@@0@Z, out of line in retail at 0x004BBE10 (landed under the descriptive leaf
    // `Set`; Ego_r donor order InitLUA / Init / CTCGraphicAppearance::SetGraphicBank = retail 0x004BBE10 / 0x004BBFC0; NAME_FIXES queue
    // land0711f). The row calls it with ecx = &OldItemRHSet (0x007CB65C, `push &vector ; push 01383A5Ch ; call`). Declaration only;
    // parameter order from the landed body (first argument -> Up +0, second -> Forward +0xC).
    void Init(const C3DVector& up, const C3DVector& forward);           // 0x004BBE10
#endif
    void SetForward(const C3DVector& forward) { Forward = forward; }
    void SetUp(const C3DVector& up) { Up = up; }
#ifdef FABLE_RETAIL_CRIGHTHANDEDSET_ROTATE
    void Rotate(const C3DVector& rotate_axis,float angle);
#endif
#ifdef FABLE_RETAIL_RIGHTHANDEDSET_INTERPOLATE_PASS30
    void MakePerpendicular() {
        Forward.Normalise();
        Up -= Forward * Up.Dot(Forward);
        Up.Normalise();
    }
#else
    void MakePerpendicular();                                            // 0x00A22E10
#endif
#ifdef FABLE_RETAIL_CRIGHTHANDEDSET_NORMALISE
    // Retail opt-in (chunk 1021, row 0x00A0C570 CCamera::SetAngleXY): FableWin.pdb ?Normalise@CRightHandedSet@@QAEXXZ (debug copy
    // 0x02E881D0; no Ego_r.pdb copy, expanded in retail): Up then Forward through C3DVector::AccurateNormalise 0x00A14440
    // (0x00A0C6CC `mov ecx,esi ; call`, 0x00A0C6D6 `lea ecx,[esi+0Ch] ; call`).
    void Normalise() { Up.AccurateNormalise(); Forward.AccurateNormalise(); }
#endif
#ifdef FABLE_RETAIL_CRIGHTHANDEDSET_CTOR_INLINE
    // Retail opt-in (chunk 794, row 0x0079ACC0 CTCSummonSpell::CreateMinion): Ego_r.pdb ??0CRightHandedSet@@QAE@ABVC3DVector@@0@Z with its
    // body visible (the out-of-line COMDAT is 0x00487050; CreateMinion builds the set in place: `mov [esp+1Ch],0 ; mov [esp+20h],0 ;
    // mov [esp+24h],3F800000h` for Up then the negated forward). Mutually exclusive with FABLE_RETAIL_CRIGHTHANDEDSET_CTOR.
    CRightHandedSet() {}
#if defined(FABLE_RETAIL_DUMMY_VILLAGER_CTOR_OUT_PASS32) && defined(_MSC_VER)
    // Inline-budget: FrameUpdate calls the visible constructor at 00487050.
    __declspec(noinline)
#endif
    CRightHandedSet(const C3DVector& up, const C3DVector& forward) : Up(up), Forward(forward) {}
#endif
#ifdef FABLE_RETAIL_CRIGHTHANDEDSET_CTOR
    // Chunk 764 (row 0x007BC004): Ego_r.pdb ??0CRightHandedSet@@QAE@XZ and ??0CRightHandedSet@@QAE@ABVC3DVector@@0@Z (retail 0x00487050,
    // out of line). Declarations only: no layout change.
    CRightHandedSet() {}
    CRightHandedSet(const C3DVector& a, const C3DVector& b);
#endif
#ifdef FABLE_RETAIL_CRIGHTHANDEDSET_DEFAULT_IDENTITY
    // Retail opt-in (chunk 1014, row 0x00703210 CThingObject::Create): FableWin.pdb ??0CRightHandedSet@@QAE@XZ (inline in retail:
    // Create builds the default set in place, `mov [esp+18h],0 ; mov [esp+1Ch],0 ; mov [esp+20h],3F800000h` Up = (0,0,1), then
    // Forward = (0,1,0)). Mutually exclusive with the other default-constructor opt-ins.
    CRightHandedSet() { Up.X = 0.0f; Up.Y = 0.0f; Up.Z = 1.0f; Forward.X = 0.0f; Forward.Y = 1.0f; Forward.Z = 0.0f; }
#endif
#ifdef FABLE_RETAIL_CRIGHTHANDEDSET_ANGLES
    // Chunk 771 (row 0x006A5D90): Ego_r.pdb ??0CRightHandedSet@@QAE@ABVC3DAngles@@@Z (out of line at 0x00A229E0; the level script's
    // AngleXY / AngleYZ / AngleXZ triple). A declaration only.
    CRightHandedSet(const class C3DAngles& angles);                      // 0x00A229E0
#endif
#ifdef FABLE_RETAIL_CRIGHTHANDEDSET_INTERPOLATE
    // agentC30 (row 0x007E15C0): Ego_r.pdb ?Interpolate@CRightHandedSet@@QBE?AV1@ABV1@M@Z, out of line at 0x00A23190
    // (reloc_bindings.tsv; called by the landed RefreshPrimitivePos 0x004BC340). A declaration only.
    CRightHandedSet Interpolate(const CRightHandedSet& other, float t) const;   // 0x00A23190
#endif
};
#endif
#endif
