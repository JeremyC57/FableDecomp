// 00405350 CIME::LoadIMESettings. Existing repository reconstruction, retained for RTM verification.
// Leaf: ?LoadIMESettings@CIME@NUISystem@@SIXAAVCPersistContext@@@Z
// NF571 (2026-12-01; one-binder closure): the six byte settings go through CPersistContext::Transfer<unsigned char> (Ego_r.pdb
//   ??$Transfer@E@CPersistContext@@QAEXPBDAAEABE@Z, the self of 0x00405A60, whose RTTI wrapper is
//   CPersistContext_TransferableComponent<unsigned char>), declared by fable_persist_context.h's `template <class T> Transfer`; was the
//   stand-in ?TransferSignedChar@CPersistContext@@QAEXPBDAACABC@Z. The six extern "C" globals and the default byte are unsigned char
//   (C linkage: the symbols do not change); the stored default bytes are the same (0xA0 = -0x60, 0x80 = -0x80).
#include "fable_ime.h"
#include "fable_persist_context.h"
#include "fable_string.h"
// 0x004045c0 is Transfer<bool> per Ego_r PDB; 0x00405a60 is signed char.

extern "C" unsigned char g_FableImeSymbolHeight_013B7CF0;
extern "C" unsigned char g_FableImeSymbolTranslucence_013B7CF1;
extern "C" unsigned char g_FableImeSymbolPlacement_013B7CF2;
extern "C" unsigned char g_FableImeCompositionTranslucence_013B7D18;
extern "C" unsigned char g_FableImeCaretWidth_013B7D20;
extern "C" unsigned char g_FableImeCaretYMargin_013B7D21;
extern "C" bool g_FableImeCancelOnOkClick_013B7D28;
extern NUISystem::CIME gIME;   // 0x013B7CD8 (Ego_d ?gIME@@3VCIME@NUISystem@@A, one PDB): EnableIME is its first member (was the stand-in g_FableImeEnabled_013B7CD8)

extern "C" fable_u32 g_FableImeSymbolColour_013B7CE4;
extern "C" fable_u32 g_FableImeSymbolColourOff_013B7CE8;
extern "C" fable_u32 g_FableImeSymbolColourText_013B7CEC;
extern "C" fable_u32 g_FableImeCandidateColourBase_013B7CF8;
extern "C" fable_u32 g_FableImeCandidateColourBorder_013B7CFC;
extern "C" fable_u32 g_FableImeCandidateColourText_013B7D00;
extern "C" fable_u32 g_FableImeCandidateColourInput_013B7D04;
extern "C" fable_u32 g_FableImeCandidateColourTargetConverted_013B7D08;
extern "C" fable_u32 g_FableImeCandidateColourConverted_013B7D0C;
extern "C" fable_u32 g_FableImeCandidateColourTargetNotConverted_013B7D10;
extern "C" fable_u32 g_FableImeCandidateColourInputError_013B7D14;

unsigned long FABLE_FASTCALL TransferIMEColour(
    CPersistContext& context,
    const CCharString& token,
    unsigned long defaultColour);

void FABLE_FASTCALL NUISystem::CIME::LoadIMESettings(
    CPersistContext& context)
{
    union DefaultValue { unsigned char byteValue; bool boolValue; } fallback;
    fallback.byteValue = 0x18;
    context.Transfer(
        "SymbolHeight",
        g_FableImeSymbolHeight_013B7CF0,
        fallback.byteValue);
    fallback.byteValue = 0xA0;
    context.Transfer(
        "SymbolTranslucence",
        g_FableImeSymbolTranslucence_013B7CF1,
        fallback.byteValue);
    fallback.byteValue = 0;
    context.Transfer(
        "SymbolPlacement",
        g_FableImeSymbolPlacement_013B7CF2,
        fallback.byteValue);
    fallback.byteValue = 0x80;
    context.Transfer(
        "CompTranslucence",
        g_FableImeCompositionTranslucence_013B7D18,
        fallback.byteValue);
    fallback.byteValue = 2;
    context.Transfer(
        "CaretWidth",
        g_FableImeCaretWidth_013B7D20,
        fallback.byteValue);
    fallback.byteValue = 1;
    context.Transfer(
        "CaretYMargin",
        g_FableImeCaretYMargin_013B7D21,
        fallback.byteValue);

#define FABLE_LOAD_IME_COLOUR(text, destination, fallback) \
    { \
        CCharString token(text, -1); \
        destination = TransferIMEColour(context, token, fallback); \
    }

    FABLE_LOAD_IME_COLOUR(
        "SymbolColor",
        g_FableImeSymbolColour_013B7CE4,
        0);
    FABLE_LOAD_IME_COLOUR(
        "SymbolColorOff",
        g_FableImeSymbolColourOff_013B7CE8,
        0x00404040);
    FABLE_LOAD_IME_COLOUR(
        "SymbolColorText",
        g_FableImeSymbolColourText_013B7CEC,
        0xFF000000);
    FABLE_LOAD_IME_COLOUR(
        "CandColorBase",
        g_FableImeCandidateColourBase_013B7CF8,
        0xFFFFFFFF);
    FABLE_LOAD_IME_COLOUR(
        "CandColorBorder",
        g_FableImeCandidateColourBorder_013B7CFC,
        0xFF000000);
    FABLE_LOAD_IME_COLOUR(
        "CandColorText",
        g_FableImeCandidateColourText_013B7D00,
        0);
    FABLE_LOAD_IME_COLOUR(
        "CandColorInput",
        g_FableImeCandidateColourInput_013B7D04,
        0x00FFFF00);
    FABLE_LOAD_IME_COLOUR(
        "CandColorTargetConv",
        g_FableImeCandidateColourTargetConverted_013B7D08,
        0x000000FF);
    FABLE_LOAD_IME_COLOUR(
        "CandColorConverted",
        g_FableImeCandidateColourConverted_013B7D0C,
        0x0000FF00);
    FABLE_LOAD_IME_COLOUR(
        "CandColorTargetNotConv",
        g_FableImeCandidateColourTargetNotConverted_013B7D10,
        0x00FF0000);
    FABLE_LOAD_IME_COLOUR(
        "CandColorInputErr",
        g_FableImeCandidateColourInputError_013B7D14,
        0x00FF0000);
    FABLE_LOAD_IME_COLOUR(
        "CandColorText",
        g_FableImeCandidateColourText_013B7D00,
        0);

#undef FABLE_LOAD_IME_COLOUR

    fallback.boolValue = true;
    context.Transfer<bool>(
        "CancelOnOKClick",
        g_FableImeCancelOnOkClick_013B7D28,
        fallback.boolValue);
    fallback.boolValue = false;
    context.Transfer<bool>(
        "EnableIME",
        gIME.enableIme_,
        fallback.boolValue);
}