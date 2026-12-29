// Virtual functions as in both PDBs and in the retail table (slot addresses beside them); off by default.
#ifdef FABLE_RETAIL_VT_CENGINESIMULATIONMANAGER
#ifndef FABLE_RETAIL_CENGINECOMPONENT
#define FABLE_RETAIL_CENGINECOMPONENT
#endif
#ifndef FABLE_RETAIL_CENGINESIMULATIONMANAGER
#define FABLE_RETAIL_CENGINESIMULATIONMANAGER
#endif
#endif
#ifndef FABLE_ENGINE_CENGINESIMULATIONMANAGER_H
#define FABLE_ENGINE_CENGINESIMULATIONMANAGER_H
#ifdef FABLE_RETAIL_CENGINESIMULATIONMANAGER
// Retail branch (chunk 731, 2026-11-03): RTTI .?AVCEngineSimulationManager@@ (vtable 0x012A394C) : CBaseClassNonCopyable (+0x0), CEngineComponent (+0x4); sizeof 0x1078 from
// CEngine::Initialise 0x00B26360 (`new` of 0x1078 bytes before the constructor call). Constructor ??0CEngineSimulationManager@@QAE@XZ 0x00B81BC0 and
// the PeekSceneFilterFlags override (?PeekSceneFilterFlags@CEngineSimulationManager@@UBEKXZ): Ego_r.pdb / FableWin.pdb. Own members are
// not modelled yet (one opaque block; the generated Ego_r model below lists their names).
#ifndef FABLE_RETAIL_CENGINECOMPONENT
#define FABLE_RETAIL_CENGINECOMPONENT
#endif
#include "rebuild_abi.h"
#include "engine/CBaseClassNonCopyable.h"
#include "engine/CEngineComponent.h"
class CEngineInit;
#ifdef FABLE_RETAIL_CENGINESIMULATIONMANAGER_MEMBERS
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/CIVCountedPointer.h"
#include "engine/CEnginePrimitiveSimulationInfo.h"
class CEngineComponentParams;
#endif
#ifdef FABLE_RETAIL_VT_CENGINESIMULATIONMANAGER
class CEngineComponentParams;
#endif
class CEngineSimulationManager : public CBaseClassNonCopyable, public CEngineComponent {
#ifdef FABLE_RETAIL_VT_CENGINESIMULATIONMANAGER
public:
    virtual ~CEngineSimulationManager();                                                                                     // slot 0
    virtual void WorldFrameUpdate(bool);                                                                                     // slot 7 of the CEngineComponent table 0x00B80790
    virtual void PausedWorldFrameUpdate();                                                                                   // slot 8 of the CEngineComponent table 0x00B80840
    virtual void FrameStart(const CEngineComponentParams&);                                                                  // slot 1 of the CEngineComponent table 0x00B81820
    virtual void FrameEnd(const CEngineComponentParams&);                                                                    // slot 2 of the CEngineComponent table 0x00B819E0
private:
#endif
public:
    CEngineSimulationManager();                // 0x00B81BC0 ??0CEngineSimulationManager@@QAE@XZ
    virtual unsigned long PeekSceneFilterFlags() const;
#ifdef FABLE_RETAIL_CENGINESIMULATIONMANAGER_GETNEXTSIMSTEPOFFSET
    // Opt-in (row 0x00B81AD0): a public member in Ego_r.pdb and FableWin.pdb, expanded in retail (0x00B80915..0x00B80922, 0x00B81AE5..0x00B81AF2).
    unsigned char GetNextSimStepOffset() { return NextSimStepOffset++; }
#endif
#ifdef FABLE_RETAIL_CENGINESIMULATIONMANAGER_MEMBERS
    // Nested opt-in (egod e03, row 0x00B81820 FrameStart): the own members in Ego_r.pdb order, names and types (struct_layouts_egor.tsv;
    // the three lists are retail STLport lists, one head-node pointer each; CPerlinNoise kept opaque) and the FrameStart override
    // ?FrameStart@CEngineSimulationManager@@UAEXABVCEngineComponentParams@@@Z (Ego_r / FableWin; a CEngineComponent virtual, so `this`
    // is the +4 subobject: retail reads the lists at [ecx+0Ch] = object +0x10). No layout change (sizeof stays 0x1078).
#ifndef FABLE_RETAIL_VT_CENGINESIMULATIONMANAGER
    virtual void FrameStart(const CEngineComponentParams& params);
#endif
private:
    std::list<CIVCountedPointer<CEnginePrimitiveSimulationInfo> > FullUpdateOnlySimulationInfoList;   // +0x10
    std::list<CIVCountedPointer<CEnginePrimitiveSimulationInfo> > AlwaysUpdateSimulationInfoList;     // +0x14
    std::list<CIVCountedPointer<CEnginePrimitiveSimulationInfo> > PausedSimulationInfoList;           // +0x18
    unsigned char NextSimStepOffset;                                     // +0x1c
    unsigned char CurrentSimStep;                                        // +0x1d
    long          MaxIterations;                                         // +0x20
    float         MaxDistanceError;                                      // +0x24
    unsigned char PerlinNoise[0x1000];                                   // +0x28 CPerlinNoise
    float         WindNoiseTime;                                         // +0x1028
    float         WindNoiseOffset;                                       // +0x102c
    float         WindNoiseSpeed;                                        // +0x1030
    float         WindNoisePerpendicular;                                // +0x1034
    float         MinWindMultiplier;                                     // +0x1038
    float         MaxWindMultiplier;                                     // +0x103c
    float         ClothWindFactor;                                       // +0x1040
    float         ClothGravityFactor;                                    // +0x1044
    C3DVector     GravityVector;                                         // +0x1048
    C3DVector     WindVector;                                            // +0x1054
    float         SimRadius;                                             // +0x1060
    float         SimFadeBegin;                                          // +0x1064
    float         Zoom;                                                  // +0x1068
    unsigned long FullUpdateOnlyStepsPending;                            // +0x106c
    unsigned long AlwaysUpdateStepsPending;                              // +0x1070
    unsigned long PausedStepsPending;                                    // +0x1074
};
#else
private:
    unsigned char _pad_0x10[0x1068];            // +0x10 members not modelled yet (Ego_r.pdb names; retail STLport sizes)
};
#endif
FABLE_STATIC_ASSERT_AT(22, sizeof(CEngineSimulationManager) == 0x1078);
#else // generated flattened Ego_r layout (the landed default, unchanged)
// GENERATED by tools/decomp_pipeline/gen_class_headers.py -- do not edit by hand.
// Donor: Ego_r.pdb (ghidra_out/struct_layouts_egor.tsv) sizeof CEngineSimulationManager = 0x1090.
// Container layout: retail STLport 4.6 (list 4, vector/map/set/string/CArray 0xc, deque 0x28, CVectorMap 0x10, bases from Fable.exe RTTI): sizeof CEngineSimulationManager = 0x1078.
// Retail evidence: 0 trusted landed function(s); reconciliation clean.
// Members are original Lionhead names; `_pad_*` are unnamed bytes; opaque
// `unsigned char X[N]` members carry their real (composite/template) type in a comment.
#include <stddef.h>
#include "rebuild_abi.h"

#pragma pack(push, 1)
class CEngineSimulationManager {
public:
    void*         __vftable;                                 // +0x00 vptr, or first dword of a flattened base subobject
    unsigned char _pad_0x04[0x4];                            // +0x04
    unsigned char _pad_0x08[0x4];                            // +0x08
    unsigned char _pad_0x0c[0x4];                            // +0x0c
    unsigned char FullUpdateOnlySimulationInfoList[0x4];     // +0x10 list<CIVCountedPointer<CEnginePrimitiveSimulationInfo>,std::allocator<CIVCountedPointer<CEnginePrimitiveSimulationInfo>_>_>
    unsigned char AlwaysUpdateSimulationInfoList[0x4];       // +0x14 list<CIVCountedPointer<CEnginePrimitiveSimulationInfo>,std::allocator<CIVCountedPointer<CEnginePrimitiveSimulationInfo>_>_>
    unsigned char PausedSimulationInfoList[0x4];             // +0x18 list<CIVCountedPointer<CEnginePrimitiveSimulationInfo>,std::allocator<CIVCountedPointer<CEnginePrimitiveSimulationInfo>_>_>
    unsigned char NextSimStepOffset;                         // +0x1c
    unsigned char CurrentSimStep;                            // +0x1d
    unsigned char _pad_0x1e[0x2];                            // +0x1e
    long          MaxIterations;                             // +0x20
    float         MaxDistanceError;                          // +0x24
    unsigned char PerlinNoise[0x1000];                       // +0x28 CPerlinNoise
    float         WindNoiseTime;                             // +0x1028
    float         WindNoiseOffset;                           // +0x102c
    float         WindNoiseSpeed;                            // +0x1030
    float         WindNoisePerpendicular;                    // +0x1034
    float         MinWindMultiplier;                         // +0x1038
    float         MaxWindMultiplier;                         // +0x103c
    float         ClothWindFactor;                           // +0x1040
    float         ClothGravityFactor;                        // +0x1044
    float         GravityVector_X;                           // +0x1048 C3DVector::X
    float         GravityVector_Y;                           // +0x104c C3DVector::Y
    float         GravityVector_Z;                           // +0x1050 C3DVector::Z
    float         WindVector_X;                              // +0x1054 C3DVector::X
    float         WindVector_Y;                              // +0x1058 C3DVector::Y
    float         WindVector_Z;                              // +0x105c C3DVector::Z
    float         SimRadius;                                 // +0x1060
    float         SimFadeBegin;                              // +0x1064
    float         Zoom;                                      // +0x1068
    unsigned long FullUpdateOnlyStepsPending;                // +0x106c
    unsigned long AlwaysUpdateStepsPending;                  // +0x1070
    unsigned long PausedStepsPending;                        // +0x1074
#ifdef FABLE_RETAIL_CENGINESIMULATIONMANAGER_ADDSIMULATIONINFO
    // Opt-in (rows 0x00B9DE90, 0x00BCFCB0, 0x00BCFDE0): the PDB spelling of 0x00B817D0. Needs CIVCountedPointer and CEnginePrimitiveSimulationInfo.
    void AddSimulationInfo(const CIVCountedPointer<CEnginePrimitiveSimulationInfo>& info, bool paused, bool full_update_only);   // 0x00B817D0
#endif
#ifdef FABLE_RETAIL_CENGINESIMULATIONMANAGER_GETWINDVECTORNOISE
    // Opt-in (row 0x00B80AD0): ?GetWindVectorNoise@CEngineSimulationManager@@QBE?AVC3DVector@@ABV2@@Z (both PDBs). Declaration only.
    class C3DVector GetWindVectorNoise(const class C3DVector& position) const;   // 0x00B80B70
#endif
#ifdef FABLE_RETAIL_CENGINESIMULATIONMANAGER_GETMAXIMUM
    // Opt-in (rows 0x00B806C0, 0x00B806D0): ?GetMaximumIterations@CEngineSimulationManager@@QBEKXZ and
    // ?GetMaximumDistanceError@CEngineSimulationManager@@QBEMXZ (PDB); both are expanded in Fable.exe.
    unsigned long GetMaximumIterations() const { return MaxIterations; }
    float GetMaximumDistanceError() const { return MaxDistanceError; }
#endif
};
#pragma pack(pop)

FABLE_STATIC_ASSERT_AT(72, sizeof(CEngineSimulationManager) == 0x1078);
FABLE_STATIC_ASSERT_AT(73, offsetof(CEngineSimulationManager, __vftable) == 0x0);
FABLE_STATIC_ASSERT_AT(74, offsetof(CEngineSimulationManager, FullUpdateOnlySimulationInfoList) == 0x10);
FABLE_STATIC_ASSERT_AT(75, offsetof(CEngineSimulationManager, AlwaysUpdateSimulationInfoList) == 0x14);
FABLE_STATIC_ASSERT_AT(76, offsetof(CEngineSimulationManager, PausedSimulationInfoList) == 0x18);
FABLE_STATIC_ASSERT_AT(77, offsetof(CEngineSimulationManager, NextSimStepOffset) == 0x1c);
FABLE_STATIC_ASSERT_AT(78, offsetof(CEngineSimulationManager, CurrentSimStep) == 0x1d);
FABLE_STATIC_ASSERT_AT(79, offsetof(CEngineSimulationManager, MaxIterations) == 0x20);
FABLE_STATIC_ASSERT_AT(80, offsetof(CEngineSimulationManager, MaxDistanceError) == 0x24);
FABLE_STATIC_ASSERT_AT(81, offsetof(CEngineSimulationManager, PerlinNoise) == 0x28);
FABLE_STATIC_ASSERT_AT(82, offsetof(CEngineSimulationManager, WindNoiseTime) == 0x1028);
FABLE_STATIC_ASSERT_AT(83, offsetof(CEngineSimulationManager, WindNoiseOffset) == 0x102c);
FABLE_STATIC_ASSERT_AT(84, offsetof(CEngineSimulationManager, WindNoiseSpeed) == 0x1030);
FABLE_STATIC_ASSERT_AT(85, offsetof(CEngineSimulationManager, WindNoisePerpendicular) == 0x1034);
FABLE_STATIC_ASSERT_AT(86, offsetof(CEngineSimulationManager, MinWindMultiplier) == 0x1038);
FABLE_STATIC_ASSERT_AT(87, offsetof(CEngineSimulationManager, MaxWindMultiplier) == 0x103c);
FABLE_STATIC_ASSERT_AT(88, offsetof(CEngineSimulationManager, ClothWindFactor) == 0x1040);
FABLE_STATIC_ASSERT_AT(89, offsetof(CEngineSimulationManager, ClothGravityFactor) == 0x1044);
FABLE_STATIC_ASSERT_AT(90, offsetof(CEngineSimulationManager, GravityVector_X) == 0x1048);
FABLE_STATIC_ASSERT_AT(91, offsetof(CEngineSimulationManager, GravityVector_Y) == 0x104c);
FABLE_STATIC_ASSERT_AT(92, offsetof(CEngineSimulationManager, GravityVector_Z) == 0x1050);
FABLE_STATIC_ASSERT_AT(93, offsetof(CEngineSimulationManager, WindVector_X) == 0x1054);
FABLE_STATIC_ASSERT_AT(94, offsetof(CEngineSimulationManager, WindVector_Y) == 0x1058);
FABLE_STATIC_ASSERT_AT(95, offsetof(CEngineSimulationManager, WindVector_Z) == 0x105c);
FABLE_STATIC_ASSERT_AT(96, offsetof(CEngineSimulationManager, SimRadius) == 0x1060);
FABLE_STATIC_ASSERT_AT(97, offsetof(CEngineSimulationManager, SimFadeBegin) == 0x1064);
FABLE_STATIC_ASSERT_AT(98, offsetof(CEngineSimulationManager, Zoom) == 0x1068);
FABLE_STATIC_ASSERT_AT(99, offsetof(CEngineSimulationManager, FullUpdateOnlyStepsPending) == 0x106c);
FABLE_STATIC_ASSERT_AT(100, offsetof(CEngineSimulationManager, AlwaysUpdateStepsPending) == 0x1070);
FABLE_STATIC_ASSERT_AT(101, offsetof(CEngineSimulationManager, PausedStepsPending) == 0x1074);

#endif // FABLE_RETAIL_CENGINESIMULATIONMANAGER
#endif // FABLE_ENGINE_CENGINESIMULATIONMANAGER_H
