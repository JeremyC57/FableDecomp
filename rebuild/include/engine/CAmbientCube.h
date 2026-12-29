#ifndef FABLE_PASS29_AMBIENT_CUBE_H
#define FABLE_PASS29_AMBIENT_CUBE_H
#ifdef FABLE_RETAIL_AMBIENT_CUBE_INTERPOLATE_PASS29
#include "engine/C3DVector.h"
// Descriptive: ambient cube, apex and level names follow the landed constructor and dump routine.
// Layout: eight 28-byte apex records with distance at +24, then the 52-byte level parameter at +224.
#include "libpk/CFader.h"
#if defined(FABLE_RETAIL_AMBIENT_CUBE_RESETDISTANCES) || defined(FABLE_RETAIL_AMBIENT_CUBE_APPLYFALLOFF)
#include "libpk/CFloatPair.h"
#endif

struct SAmbientApex {
    C3DVector m_offset;
    C3DVector m_position;
    float     m_minDistance;
    SAmbientApex() : m_offset(0.0f, 0.0f, 0.0f), m_position(0.0f, 0.0f, 0.0f) {}
};

class CAmbientCube {
public:
    SAmbientApex m_apexes[8];
    CRampedParam m_level;
    CAmbientCube(float size);
#ifdef FABLE_RETAIL_AMBIENT_EVENT_PASS32
    float GetLevel() const;
#endif
    void SetCentre(const C3DVector& centre);
#ifdef FABLE_RETAIL_AMBIENT_CUBE_RESETDISTANCES   // opt-in (kit C_PKTABLES_5)
    void ResetDistances(const CFloatPair& range);                        // 0x00C457E0
#endif
#ifdef FABLE_RETAIL_AMBIENT_CUBE_APPLYFALLOFF   // opt-in (kit C_NHEAD_3)
    void ApplyFalloff(const CFloatPair& distances);                      // 0x00C458A0
#endif
    void InterpolateLevel(const C3DVector& factors,float time);
#ifdef FABLE_RETAIL_AMBIENT_CUBE_UPDATELEVEL
    // Opt-in (NFB11 run ambcube, row 0x00C36430): retail 0x00C36430 calls 0x00C45980 with this = &cube (+0x4C) and one float (`push ecx;
    // fstp [esp]`), bound as ?UpdateLevel@CAmbientCube@@QAEXM@Z (reloc_bindings; descriptive, vendor naming V2).
    void UpdateLevel(float dt);                                          // 0x00C45980
#endif
};


#endif
#endif
