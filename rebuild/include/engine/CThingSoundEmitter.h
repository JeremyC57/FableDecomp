#ifndef FABLE_ENGINE_CTHINGSOUNDEMITTER_H
#define FABLE_ENGINE_CTHINGSOUNDEMITTER_H
#include "engine/CThing.h"
#ifdef FABLE_RETAIL_CTHINGSOUNDEMITTER_SOUNDEMITTER
#include "engine/CASoundEmitter.h"
class CASoundBank;
class CSoundInit;
class CCharString;
#endif
#ifdef FABLE_RETAIL_CTHINGSOUNDEMITTER_MEMBERS
// Nested retail opt-in (agentSND2, 2026-11-10; needs FABLE_RETAIL_CTHINGSOUNDEMITTER_SOUNDEMITTER): the tail members typed as
// Ego_r.pdb types them (PAttachedThing CIntelligentPointer<const CThing>, Pos C3DVector); the class is byte-packed from +0x98
// (PAttachedThing +0x9D and Pos +0xA6 are unaligned: landed ctor 0x008367B0 / dtor 0x00836A50 / ConstructFromParams 0x00836910).
#include "engine/CIntelligentPointer.h"
#include "engine/C3DVector.h"
#pragma pack(push, 1)
#endif
// Retail opt-in (Codex pass 12): original PDB sole base and full native allocation.
// AttachedToThing, PAttachedThing, ContinuePlayingAfterAttachedThingDeath, Pos; complete tail through+b8, native allocation527340.
class CThingSoundEmitter:public CThing {
#ifdef FABLE_RETAIL_CTHINGSOUNDEMITTER_CTOR   // agent BEH8 (row 0x00527340 CThingSoundEmitter::Alloc): the default ctor, Ego_r.pdb + FableWin.pdb ??0CThingSoundEmitter@@QAE@XZ; user-declared public (R1_CTOR_FLAGS.tsv); declaration only
public: CThingSoundEmitter();                                   // 0x008367B0
protected:
#endif
#ifdef FABLE_RETAIL_CTHINGSOUNDEMITTER_TALKFRIEND
    // Opt-in (chunk 1024, row 0x006E2ED0 CTCTalk::GetCurrentLipSyncFrameData): retail TLC CTCTalk reads PSoundEmitter (+0x98) in
    // place (`mov edi,[eax+98h]`, 0x006E3004); no accessor in either PDB name set, so modelled as a friend (unproven). No layout change.
    friend class CTCTalk;
#endif
protected:
#ifdef FABLE_RETAIL_CTHINGSOUNDEMITTER_SOUNDEMITTER
    // Retail opt-in (agentSND2, 2026-11-10): +0x98 is the thing's sound emitter -- OnCreate 0x00836740 stores
    // CASoundManager::Create3DEmitter(Pos) (PSoundManager slot 4) here, ~CThingSoundEmitter 0x00836A50 hands it back through
    // DestroyPEmitter (slot 5), and the Ego_r.pdb forwarders PlaySample / PlaySoundEvent / IsSampleLoadedAndPlaying /
    // IsSamplePlaying / StopSpecificSample / ReleaseLoop / SetSpecificSamplePitch / SetSpecificSampleVolume call its
    // CASoundEmitter slots 3 / 4 / 21 / 22 / 9 / 13 / 6 / 7. The member is absent from the donor PDBs: descriptive name.
    CASoundEmitter* PSoundEmitter; // +98
#else
    unsigned char _pad_0x98[4]; // Native-only pointer, ctor8367c9; absent from all three donor PDBs, identity unresolved.
#endif
    bool AttachedToThing; // +9c, ctor8367d3 and writes836981/8369af
#ifdef FABLE_RETAIL_CTHINGSOUNDEMITTER_MEMBERS
    CIntelligentPointer<const CThing> PAttachedThing; // +9d
    bool ContinuePlayingAfterAttachedThingDeath; // +a5, ctor8367e5
    C3DVector Pos; // +a6
#else
    unsigned char PAttachedThing[8]; // +9d CIntelligentPointer<const CThing>; ctor8367bb,8367df
    bool ContinuePlayingAfterAttachedThingDeath; // +a5, ctor8367e5
    unsigned char Pos[12]; // +a6 C3DVector; native8369c2 takes this exact unaligned address
#endif
    unsigned char _pad_0xb2[6];
public: static CClass* __fastcall Alloc();
#ifdef FABLE_RETAIL_CTHINGSOUNDEMITTER_CREATE
    // Opt-in (chunk 1024, row 0x006B3B80 CEnvironment::LightingFlash): Ego_r.pdb / FableWin.pdb
    // ?Create@CThingSoundEmitter@@SIPAV1@ABVC3DVector@@PBVCThing@@_N@Z (public static __fastcall), out of line in retail at 0x008369F0
    // (landed; position in ecx, parent in edx, the bool on the stack). Declaration only.
    static CThingSoundEmitter* __fastcall Create(const C3DVector& pos, const CThing* parent, bool attached);   // 0x008369F0
#endif
#ifdef FABLE_RETAIL_CTHINGSOUNDEMITTER_SOUNDEMITTER
    // Ego_r.pdb members (agentSND2 opt-in): the sound forwarders.
    unsigned long PlaySample(CASoundBank& bank, long sample, bool loop, const CSoundInit& init, bool attached);   // 0x00836810
    unsigned long PlaySoundEvent(CASoundBank& bank, const CCharString& name, bool loop, CSoundInit& init, bool attached);   // 0x00836840
    bool IsSamplePlaying(unsigned long sampleID) const;                                    // 0x00836870
    bool IsSampleLoadedAndPlaying(unsigned long sampleID) const;                           // 0x008368A0
    void StopSpecificSample(unsigned long sampleID);                                       // 0x008368D0
    void ReleaseLoop(unsigned long sampleID);                                              // 0x008368F0
    void SetSpecificSamplePitch(unsigned long sampleID, float pitch);
    void SetSpecificSampleVolume(unsigned long sampleID, float volume);
#ifdef FABLE_RETAIL_CTHINGSOUNDEMITTER_STOPALLCRITERIACONTAININGSTRING
    // Nested opt-in (AUTH22 2026-11-22, row 0x0066B370 CTCSoundPlayer::PlayAllSoundEvents): the inline forwarder to CASoundEmitter slot 12
    // StopAllCriteriaContainingString (+0x30), the same shape as the Ego_r.pdb forwarders above (null test on PSoundEmitter, then the
    // virtual). Retail expands it at 0x0066B769: `mov ecx,[eax+98h] ; test ecx,ecx ; je ; mov eax,[ecx] ; push edi ; call [eax+30h]`
    // (the emitter loaded once, straight into ecx). TLC-only: neither PDB has a CThingSoundEmitter member for slot 12 (the code of the
    // caller's arm is absent from Ego_d's line table, lines 216..227), so the forwarder's NAME is DESCRIPTIVE: it repeats the slot's
    // Anniversary name as the eight PDB forwarders do. No layout change.
    void StopAllCriteriaContainingString(const CCharString& text) { if (PSoundEmitter) PSoundEmitter->StopAllCriteriaContainingString(text); }
#endif
protected:
    virtual bool OnCreate();                                                               // 0x00836740 ?OnCreate@CThingSoundEmitter@@MAE_NXZ
public:
    virtual ~CThingSoundEmitter();                                                         // 0x00836A50
#endif
#ifdef FABLE_RETAIL_CTHINGSOUNDEMITTER_OVERRIDES   // agent BEH24 (the 0x004C9030 unit, ctor row 0x008367B0; with FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
// and _SOUNDEMITTER, which declares slot 8 OnCreate and the destructor): the other CThing virtuals ??_7CThingSoundEmitter 0x01272C24 overrides.
// Slot 19 0x00836780 ?WorldUpdate@CThingSoundEmitter@@UAE_NXZ (Ego_r 0x0082A5A0 + FableWin 0x027F7BB0), slot 21 0x00836AD0
// ?RenderUpdate@CThingSoundEmitter@@UAE_NPBVCInterpolationInfo@@@Z (Ego_r 0x0082A5B0 + FableWin 0x027F7BE0), slot 27 0x00836BD0
// ?DrawIsDrawable@CThingSoundEmitter@@UBE_NXZ (FableWin 0x027F7860; one PDB set). All public virtual. Declarations only, no layout change.
public:
    virtual bool WorldUpdate();                                                            // slot 19 0x00836780
    virtual bool RenderUpdate(const CInterpolationInfo* p0);                               // slot 21 0x00836AD0
    virtual bool DrawIsDrawable() const;                                                   // slot 27 0x00836BD0
#endif
};
#ifdef FABLE_RETAIL_CTHINGSOUNDEMITTER_MEMBERS
#pragma pack(pop)
#endif
FABLE_STATIC_ASSERT_AT(74, sizeof(CThingSoundEmitter)==0xb8);
#endif
