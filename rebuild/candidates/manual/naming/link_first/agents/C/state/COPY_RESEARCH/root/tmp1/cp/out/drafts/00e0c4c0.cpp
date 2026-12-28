// CQ_UndeadRisingScript::LampChecker() -- each time the graveyard is (re)loaded, recreate the light effect at every activated lamp and note the lamps whose light did not survive; while any lamp is out and the graveyard stays loaded, retry the missing lights once a second until all are back
// Revisit: inline-depth -- byte-exact, but reached with #pragma inline_depth regions retail most likely never wrote; redo pragma-free once the retail mechanism is found (owner 2026-11-02; docs/pipeline/INLINE_DEPTH_REVISIT.md).
// Leaf: LampChecker
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Flags: /GS
// Retail: Fable.exe (TLC, VC7.1) @ 0x00E0C4C0, 1197 bytes (int3 padded to 1200); /GS cookie (bool LampOut[8] array).
// Callees: CCharString 0x0099EBF0 / ~ 0x0099EAE0, IsActiveThreadTerminating 0x00CB7940, ~CScriptThing 0x004AA840,
//   CScriptThing::IsAlive 0x004AB130 (called at the first site, inlined at the second), __security_check_cookie 0x00BFE9F9;
//   Game slots 7, 11, 100 CreateEffect, 376 Pause.
// Layout (retail = Ego_r.pdb - 0x14): LightsActivated[8] +0x54, activation_points +0x60 (STLport vector<CScriptThing>).
// NScript (sweep 3): the script classes live in namespace NScript (Ego_r/FableWin name sets, e.g.
//   ?IsHeroDressedAsLady@CV_BordelloScript@NScript@@QAE_NXZ; every CV_/CQ_ script class is spelled ...@NScript@@ and
//   class-keyed); this row's class is now declared there (wrapped, struct->class). Same bytes.
class CCharString { public:
    void* PStringData;
    CCharString(const char* text, long length = -1);    // 0x0099EBF0
    CCharString(const CCharString& other);              // 0x0099EC30
    ~CCharString();                                     // 0x0099EAE0
    const CCharString& operator=(const char* text);           // 0x0099EFE0
};
class CWideString { public:
    void* PStringData;
    CWideString(const unsigned short* text);            // 0x0099B6B0
    ~CWideString();                                     // 0x0099B510
};
#include "engine/C3DVector.h"
#include "engine/CBaseClass.h"                         // CBaseClass() 0x0099A2D0, ~CBaseClass 0x0099A2E0
#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CSCRIPTTHING_INLINE_ISALIVE        // 0x004AB130: called at the first site, expanded at the second
#include "engine/CScriptThing.h"
namespace std {
template<class T> class allocator { };
template<class T, class A = allocator<T> > class vector {
public:
    T* _M_start;
    T* _M_finish;
    T* _M_end_of_storage;
    T& operator[](unsigned int n) { return _M_start[n]; }
};
}
// CGameScriptInterface is the retail game-script interface from the shared headers (FABLE_RETAIL_NSCRIPT opt-in:
//   CGameScriptInterface : CGameScriptInterfaceBase : CBaseClassNonCopyable : CBaseClass, vtable 0x01260F0C, 918 slots).
#include "engine/CGameScriptInterface.h"
// CScriptBase: the retail NScript model from the shared headers (FABLE_RETAIL_NSCRIPT: CScriptBase :
//   CBaseClassNonCopyable : CBaseClass, vtable 0x012C1648, 5 slots, 0x40).
#include "engine/CScriptBase.h"
namespace NScript {
class CQ_UndeadRisingScript : public CScriptBase {
public:
    CGameScriptInterface* Game;                         // +0x40
    void*                 PMasterData;                  // +0x44
    unsigned long number_of_zombie_tokens_in_right_area;    // +0x48
    unsigned long number_of_boss_kills_in_right_area;   // +0x4c
    bool HeroReachedCentre;                             // +0x50
    bool BossCutscenePlayed;                            // +0x51
    bool MissionSucceeded;                              // +0x52
    bool MissionFailed;                                 // +0x53
    bool LightsActivated[8];                            // +0x54
    long quest_status;                                  // +0x5c
    std::vector<CScriptThing> activation_points;        // +0x60
    void LampChecker();
};
} // namespace NScript
using NScript::CQ_UndeadRisingScript;

void NScript::CQ_UndeadRisingScript::LampChecker()
{
    bool lampOut[8];
    while (!Game->IsLevelLoaded("GraveYard_2")) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    for (long i = 0; i < 8; ++i) {
        if (IsActiveThreadTerminating())
            return;
        lampOut[i] = false;
    }
    if (IsActiveThreadTerminating())
        return;
    while (!IsActiveThreadTerminating()) {
        while (Game->IsLevelLoaded("GraveYard_2") != false) {
            Game->NewScriptFrame();
            if (IsActiveThreadTerminating())
                return;
        }
        if (IsActiveThreadTerminating())
            return;
        while (!Game->IsLevelLoaded("GraveYard_2")) {
            Game->NewScriptFrame();
            if (IsActiveThreadTerminating())
                return;
        }
        if (IsActiveThreadTerminating())
            return;
        bool anyOut = false;
        for (long i = 0; i < 8; ++i) {
            if (IsActiveThreadTerminating())
                return;
            if (LightsActivated[i]) {
                if (IsActiveThreadTerminating())
                    return;
                CScriptThing light = Game->CreateEffect("GRAVEYARD_CIRCLE_LIGHT_SMALL", activation_points[i].GetPos(), "", 0.0f, false, false);
#pragma inline_depth(0)
                if (!light.IsAlive()) {
#pragma inline_depth()
                    if (IsActiveThreadTerminating())
                        return;
                    lampOut[i] = true;
                    anyOut = true;
                }
            }
        }
        if (IsActiveThreadTerminating())
            return;
        while (anyOut && Game->IsLevelLoaded("GraveYard_2")) {
            Game->NewScriptFrame();
            if (IsActiveThreadTerminating())
                return;
            Game->Pause(1.0f);
            anyOut = false;
            for (long i = 0; i < 8; ++i) {
                if (IsActiveThreadTerminating())
                    return;
                if (lampOut[i]) {
                    if (IsActiveThreadTerminating())
                        return;
                    CScriptThing light = Game->CreateEffect("GRAVEYARD_CIRCLE_LIGHT_SMALL", activation_points[i].GetPos(), "", 0.0f, false, false);
                    if (!light.IsAlive()) {
                        if (IsActiveThreadTerminating())
                            return;
                        anyOut = true;
                    } else {
                        if (IsActiveThreadTerminating())
                            return;
                        lampOut[i] = false;
                    }
                }
            }
            if (IsActiveThreadTerminating())
                return;
        }
        if (IsActiveThreadTerminating())
            return;
        Game->NewScriptFrame();
    }
}