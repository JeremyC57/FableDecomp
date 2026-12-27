#ifndef FABLE_ENGINE_NPLAYERGUI_CSCREENMESSAGE_H
#define FABLE_ENGINE_NPLAYERGUI_CSCREENMESSAGE_H
// NPlayerGui::CScreenMessage (account C, 2026-12-27): one entry of CPlayerGui::ScreenMessages (+0x328). Members, access and functions as in the class
// records of Ego_r.pdb and FableWin.pdb; 0x10 bytes in Ego_r.pdb and in Fable.exe (CWideString is one word in both).
#ifndef FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CWIDESTRING
#endif
#include "rebuild_abi.h"
#include "fable_string.h"
namespace NPlayerGui {
class CScreenMessage {
public:
    CScreenMessage(const CWideString& text, long frames_to_show_for, long number_of_characters_showing);   // 0x00438020
    CWideString GetText() const;                                         // 0x004380A0
    void Update();                                                       // 0x00438770
    bool IsStillShowingText() const { return FramesToShowFor > 0; }
    long GetNumberOfLines() const { return LinesInText; }
    bool IsHardCoded() const;                                            // 0x004381B0
private:
    CWideString Text;                                                    // +0x00
    long        FramesToShowFor;                                         // +0x04
    long        NumberOfCharactersShowing;                               // +0x08
    long        LinesInText;                                             // +0x0c
};
}
FABLE_STATIC_ASSERT(sizeof(NPlayerGui::CScreenMessage) == 0x10);
#endif // FABLE_ENGINE_NPLAYERGUI_CSCREENMESSAGE_H
