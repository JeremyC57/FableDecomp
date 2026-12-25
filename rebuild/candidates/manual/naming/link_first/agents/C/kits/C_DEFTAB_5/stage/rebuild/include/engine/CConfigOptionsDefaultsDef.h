#ifndef FABLE_PASS22_CONFIGOPTIONSDEFAULTSDEF_H
#define FABLE_PASS22_CONFIGOPTIONSDEFAULTSDEF_H
#ifdef FABLE_RETAIL_CCONFIGOPTIONSDEFAULTSDEF_PASS22
#include "engine/CParentDefClassBase.h"
class CConfigOptionsDefaultsDef : public CParentDefClassBase {      // Ego_r.pdb members at retail offsets (Ego_r - 4), sizeof 0x74
public:
    unsigned long Antialiasing;                                      // +0x3c
    long          ResolutionWidth;                                   // +0x40
    long          ResolutionHeight;                                  // +0x44
    long          BitDepth;                                          // +0x48
    long          MinResolutionWidth;                                // +0x4c
    long          MinResolutionHeight;                               // +0x50
    float         TextureDetail;                                     // +0x54
    float         MaxTextureDetail;                                  // +0x58
    float         ShadowDetail;                                      // +0x5c
    float         MaxShadowDetail;                                   // +0x60
    float         MeshDetail;                                        // +0x64
    float         MaxMeshDetail;                                     // +0x68
    float         EffectsDetail;                                     // +0x6c
    float         MaxEffectsDetail;                                  // +0x70
#ifdef FABLE_RETAIL_CCONFIGOPTIONSDEFAULTSDEF_DEF_OVERRIDES
    // Opt-in (row 0x00434660): the class's own functions in the class table 0x0123125C of Fable.exe, as the PDB class record declares them. Declarations only.
public:
    virtual void Transfer(class CPersistContext&);            // slot 18, Ego_r.pdb 0x00442750, FableWin.pdb 0x0194B9F9
    virtual void Copy(const class CDefClassBase*);            // slot 19, Ego_r.pdb 0x00442C00, FableWin.pdb 0x0194B9CF
    virtual unsigned long GetSizeofClass();                   // slot 20, Ego_r.pdb 0x00442740, FableWin.pdb 0x0194B9EA
#endif
#ifdef FABLE_RETAIL_CCONFIGOPTIONSDEFAULTSDEF_ALLOC
    // Opt-in (row 0x00434660): the static allocator ?Alloc@CConfigOptionsDefaultsDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb 0x004429A0, FableWin.pdb 0x0194B93B). Declaration only.
public:
    static class CDefClassBase* FABLE_FASTCALL Alloc();
#endif
};

#else
#include "engine/_quarantine/CConfigOptionsDefaultsDef.h"
#endif
#endif
