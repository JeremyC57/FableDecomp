// Leaf: ?PlayCutsceneSound@@YIXAAV?$map@HVCCharString@@U?$less@H@std@@V?$allocator@U?$pair@$$CBHVCCharString@@@std@@@3@@std@@H@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_CSTRINGPARSER
#define FABLE_RETAIL_CSTRINGPARSER_DTOR_OUTOFLINE
#define FABLE_RETAIL_CBASICSTRING_COMPARE_BODY
#define FABLE_RETAIL_CBASICSTRING_TEXT_EQ_COMPARE_ZERO
#define FABLE_RETAIL_BEARDY_ORIGINAL_TEXT_COMPARISON_PASS27
#define FABLE_RETAIL_CCHARSTRING_FORCEINLINE_TEXT_EQ
#define FABLE_RETAIL_CCHARSTRING_FORCEINLINE_ISEMPTY
// Inline-budget: the lookup remains an out-of-line 56-byte copy. The equality
// expands inside the loop and calls the independently verified 40-byte Compare.
#define FABLE_RETAIL_CUTSCENE_SOUND_LOOKUP_OWNER_PASS32
#define FABLE_RETAIL_CUTSCENE_SOUND_KEY_LOOKUP_PASS32
#include "fable_string.h"
#include "stlport/fable_map.h"
#include "engine/CStringParser.h"
#include "engine/CSymbolMap.h"
#include "engine/CGameScriptInterfaceBase.h"


extern CGameScriptInterfaceBase* pDSTGame;
extern CSymbolMap* AtmosMusicType;
extern bool GlobalCutsceneOverridingMusic;

#ifdef _MSC_VER
#pragma optimize("y", off)
#pragma optimize("s", on)
#endif
void FABLE_FASTCALL PlayCutsceneSound(std::map<int, CCharString>& SoundFrame, int frame)
{
    std::map<int, CCharString>::iterator iter = SoundFrame.find(frame);
    CCharString command;
    if (iter != SoundFrame.end() && !iter->second.IsEmpty())
        command = CCharString(iter->second);
    if (!command.IsEmpty()) {
        CStringParser parser(command);
        while (parser.NextItemExists()) {
            CCharString name = parser.ReadAsString();
            if (name == "Play2DSound") {
                CCharString arg = parser.ReadAsString();
                pDSTGame->Play2DSound(arg);
            }
            if (name == "PlayMusic") {
                CCharString arg = parser.ReadAsString();
                long symbol = AtmosMusicType->GetSymbolSLONG(arg);
                if (symbol != -1) {
                    pDSTGame->OverrideMusic(static_cast<EMusicSetType>(symbol), true, false);
                    GlobalCutsceneOverridingMusic = true;
                }
            }
            if (name == "StopMusic")
                pDSTGame->StopOverrideMusic(true);
            parser.SkipPastNewline();
        }
    }
}

#ifdef _MSC_VER
#pragma optimize("",on)
#endif
