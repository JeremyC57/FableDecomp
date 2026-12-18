// CTCTalk::GetSpeechDurationInFrames(long sample) const -- a speech sample's length in frames: the lip-sync entry's duration (seconds) times the frame rate, or the default speech duration when there is no lip-sync bank or entry
// Leaf: ?GetSpeechDurationInFrames@CTCTalk@@ABEJJ@Z
// Naming wave 18: the global stand-in g_framesPerSecond (0x01375550) is the protected static long CMainGameComponent::ConstantFPS, read through the
//   inline static accessor GetConstantFPS() as retail code outside the class does (name-only: the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) @ 0x006E2940, 93 bytes (+ int3 padding), thiscall `ret 4`.
// Sound manager (agentSND2, 2026-11-10): the "symbol map" at 0x013B8394 is PSoundManager (engine/CASoundManager.h); its bank lookups carry the Fable Anniversary 360 PDB names under FABLE_RETAIL_CASOUNDMANAGER_BANKLOOKUP (GetPLipSyncBank 0x009916F0, GetAnyPLipSyncBank 0x00991720, GetPSoundBank(const CLipSyncDataBank&) 0x00991690 descriptive); was a local CSymbolMap.
// Identity: Ego_r.pdb name set `?GetSpeechDurationInFrames@CTCTalk@@ABEJJ@Z` (private const, long(long)); the landed
//   CTCTalk::SetUpSpeechSample 0x006E2A50 calls it as "GetSampleDurationFrames" (call site 0x006E2ADE), the bank setter
//   0x006E29A0 at 0x006E29FD. The catalog's "CAnimateThing_FindAndAddMeshSymbol" is descriptive.
// Callees: the default speech bank getter @ 0x00686D70, CASoundManager::GetPLipSyncBank @ 0x009916F0 / GetAnyPLipSyncBank
//   @ 0x00991720 (the inlined GetPLipSyncBank 0x006E2860), CLipSyncDataBank::GetPEntry(unsigned long) @ 0x00A42830 (landed),
//   __ftol2 @ 0x00BFEA70 (the float-to-long conversion).
// Globals: the speech-bank map @ 0x013B8394, CMainGameComponent::GetConstantFPS() @ 0x01375550, the default speech duration in frames
//   @ 0x013BAB90 (statically initialised to 5 * CMainGameComponent::GetConstantFPS(), landed initialiser 0x0121E3D0).
// Layout: CTCTalk (Ego_r.pdb) PSpeechBank +0x24; the 8-byte lip-sync entry holds its duration (float seconds) at +4.
// Shape: GetPLipSyncBank inlined (its zero result threads straight to the default exit); `duration * fps` loads the
//   converted global first (`fild ; fmul [eax+4]`); two `ret 4` exits.
// Name fix (agentNF26, 2026-11-12, FAM09 follow-up): the object binders below now use the PDB object names (Ego_r.pdb + FableWin.pdb
//   `dynamic initializer for '...'`, defining rows named by agentFAM09):
//   0x013BAB90 MIN_SPEECH_FRAMES (anonymous namespace, const; initializer 0x0121E3D0), was g_DefaultSpeechDurationFrames.
#define FABLE_RETAIL_CLIPSYNCDATABANK_HPORT_00A42830
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CLIPSYNCDATABANK_CLASS
#define FABLE_RETAIL_CLIPSYNCDATABANK_RTTI_DECLS
#include "engine/CLipSyncDataBank.h"
#include "rebuild_abi.h"
class CASoundBank;
class CThing;

struct CLipSyncEntry {                                      // 8 bytes
    void* m_pData;                                          // +0x00
    float Duration;                                         // +0x04 seconds
};



#define FABLE_RETAIL_CASOUNDMANAGER_BANKLOOKUP
#include "engine/CASoundManager.h"
class CMainGameComponent {
protected:
    static long ConstantFPS;                             // 0x01375550 ?ConstantFPS@CMainGameComponent@@1JA (protected static)
public:
    static long __fastcall GetConstantFPS() { return ConstantFPS; }   // Ego_r / FableWin ?GetConstantFPS@CMainGameComponent@@SIJXZ (inline)
};
namespace { extern const long MIN_SPEECH_FRAMES; }                  // 0x013BAB90

class CTCBase
{
protected:
    const CASoundBank& PeekSampleBank() const;   // 0x00686D70
};

class CTCTalk : public CTCBase {
public:
    void* m_pVtable;                                        // +0x00 CTCBase
    CThing* ParentThing;                                    // +0x04
    bool ToBeRemoved;                                       // +0x08
    bool IsInGlobalUpdateTCs;                               // +0x09
    long SpeechSample;                                      // +0x0C
    long SampleStartedFrame;                                // +0x10
    long SampleDurationFrames;                              // +0x14
    long Attitude;                                          // +0x18
    float MimeStartTime;                                    // +0x1C
    float SampleLoadedTime;                                 // +0x20
    CASoundBank* PSpeechBank;                               // +0x24

private:
    const CLipSyncDataBank* GetPLipSyncBank() const         // out of line @ 0x006E2860
    {
        const CLipSyncDataBank* lipSync = 0;
        if (PSoundManager) {
            const CASoundBank* bank = PSpeechBank ? PSpeechBank : (&PeekSampleBank());
            lipSync = PSoundManager->GetPLipSyncBank(*bank);
            if (!lipSync)
                lipSync = PSoundManager->GetAnyPLipSyncBank();
        }
        return lipSync;
    }
    long GetSpeechDurationInFrames(long sample) const;
};

long CTCTalk::GetSpeechDurationInFrames(long sample) const
{
    const CLipSyncDataBank* lipSync = GetPLipSyncBank();
    if (lipSync) {
        const CLipSyncEntry* entry = reinterpret_cast<const CLipSyncEntry*>(reinterpret_cast<const CLipSyncDataBank*>(lipSync)->CLipSyncDataBank::PeekLipSyncInfo(sample));
        if (entry)
            return (long)(entry->Duration * CMainGameComponent::GetConstantFPS());
    }
    return MIN_SPEECH_FRAMES;
}