// std::_Construct(NSpeechGainManager::CActiveDialogueInfo*, const NSpeechGainManager::CActiveDialogueInfo&) -- placement copy of an active-dialogue record: speaking-thing intelligent pointer, sound id, layer, layer-head flag, output gain
// Retail: Fable.exe @ 0x006E4BD0, 63 bytes; __fastcall-shaped STLport helper (ecx = element slot, edx = source element).
// Callees: CBaseIntelligentPointer ctor 0x00A01B10, GetPItem 0x00A01B50, SetPItem 0x00A01B90.
// Leaf: ?_Construct@N006e4bd0@@YIXPAUCActiveDialogueInfo@1@ABU21@@Z
// NF95 2026-11-19 (q11285): the NSpeechGainManager::EDialogueLayer enumerators are the PDB names (engine/NSpeechGainManager.h;
//   Ego_d.pdb LF_FIELDLIST 0x14C96, installed-game header_enums.csv): DIALOGUE_LAYER_FOREGROUND 0, _MIDGROUND 1, _BACKGROUND 2, _LAST 3;
//   were the stand-ins DIALOGUE_LAYER_0 / _1 / _2 / _NONE / _COUNT or a bare cast.
#include "fable_compiler.h"
inline void* operator new(unsigned int, void* p) { return p; }   // placement new (STLport <new>)
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#include "engine/CIntelligentPointer.h"
class CThing;
namespace N006e4bd0 {
enum EDialogueLayer { DIALOGUE_LAYER_FOREGROUND };
struct CActiveDialogueInfo {                     // NSpeechGainManager::CActiveDialogueInfo (PDB, sizeof 0x18)
    CIntelligentPointer<CThing> ThingSpeaking;   // +0x00 (vtable 0x01238C6C)
    unsigned long               SoundID;         // +0x08
    EDialogueLayer              Layer;           // +0x0C
    bool                        IsLayerHead;     // +0x10
    float                       OutputGain;      // +0x14
    FABLE_FORCEINLINE CActiveDialogueInfo(const CActiveDialogueInfo& o)   // the implicit memberwise copy, spelled out so VC7.1 inlines it
        : ThingSpeaking(o.ThingSpeaking), SoundID(o.SoundID), Layer(o.Layer), IsLayerHead(o.IsLayerHead), OutputGain(o.OutputGain) { }
};

// STLport _Construct: placement-copy one element (null-checked placement new, then the implicit copy constructor)
void __fastcall _Construct(CActiveDialogueInfo* p, const CActiveDialogueInfo& value)
{
    if (p != 0)
        new (p) CActiveDialogueInfo(value);
}
}