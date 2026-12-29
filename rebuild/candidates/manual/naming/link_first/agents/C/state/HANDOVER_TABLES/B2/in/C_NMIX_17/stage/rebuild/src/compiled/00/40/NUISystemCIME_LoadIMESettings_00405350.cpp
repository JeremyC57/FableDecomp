// 00405350 CIME::LoadIMESettings. Existing repository reconstruction, retained for RTM verification.
// Leaf: ?LoadIMESettings@CIME@NUISystem@@SIXAAVCPersistContext@@@Z
// NF571 (2026-12-01; one-binder closure): the six byte settings go through CPersistContext::Transfer<unsigned char> (Ego_r.pdb
//   ??$Transfer@E@CPersistContext@@QAEXPBDAAEABE@Z, the self of 0x00405A60, whose RTTI wrapper is
//   CPersistContext_TransferableComponent<unsigned char>), declared by fable_persist_context.h's `template <class T> Transfer`; was the
//   stand-in ?TransferSignedChar@CPersistContext@@QAEXPBDAACABC@Z. The settings are the members of gIME (fable_ime.h; Ego_r.pdb CIME and IMEUI_APPEARANCE).
#define FABLE_RETAIL_CIME
#include "fable_ime.h"
#include "fable_persist_context.h"
#include "fable_string.h"
// 0x004045C0 is Transfer<bool>, 0x00405A60 Transfer<unsigned char> (Ego_r.pdb).

extern NUISystem::CIME gIME;   // 0x013B7CD8 (?gIME@@3VCIME@NUISystem@@A in all three PDBs): Appearance is at +0x0C, CancelOnOKClick at +0x50

unsigned long FABLE_FASTCALL TransferIMEColour(
    CPersistContext& context,
    const CCharString& token,
    unsigned long defaultColour);

void FABLE_FASTCALL NUISystem::CIME::LoadIMESettings(
    CPersistContext& context)
{
    context.Transfer(
        "SymbolHeight",
        gIME.Appearance.symbolHeight,
        static_cast<unsigned char>(0x18));
    context.Transfer(
        "SymbolTranslucence",
        gIME.Appearance.symbolTranslucence,
        static_cast<unsigned char>(0xA0));
    context.Transfer(
        "SymbolPlacement",
        gIME.Appearance.symbolPlacement,
        static_cast<unsigned char>(0));
    context.Transfer(
        "CompTranslucence",
        gIME.Appearance.compTranslucence,
        static_cast<unsigned char>(0x80));
    context.Transfer(
        "CaretWidth",
        gIME.Appearance.caretWidth,
        static_cast<unsigned char>(2));
    context.Transfer(
        "CaretYMargin",
        gIME.Appearance.caretYMargin,
        static_cast<unsigned char>(1));

#define FABLE_LOAD_IME_COLOUR(text, destination, fallback) \
    { \
        CCharString token(text, -1); \
        destination = TransferIMEColour(context, token, fallback); \
    }

    FABLE_LOAD_IME_COLOUR(
        "SymbolColor",
        gIME.Appearance.symbolColor,
        0);
    FABLE_LOAD_IME_COLOUR(
        "SymbolColorOff",
        gIME.Appearance.symbolColorOff,
        0x00404040);
    FABLE_LOAD_IME_COLOUR(
        "SymbolColorText",
        gIME.Appearance.symbolColorText,
        0xFF000000);
    FABLE_LOAD_IME_COLOUR(
        "CandColorBase",
        gIME.Appearance.candColorBase,
        0xFFFFFFFF);
    FABLE_LOAD_IME_COLOUR(
        "CandColorBorder",
        gIME.Appearance.candColorBorder,
        0xFF000000);
    FABLE_LOAD_IME_COLOUR(
        "CandColorText",
        gIME.Appearance.candColorText,
        0);
    FABLE_LOAD_IME_COLOUR(
        "CandColorInput",
        gIME.Appearance.compColorInput,
        0x00FFFF00);
    FABLE_LOAD_IME_COLOUR(
        "CandColorTargetConv",
        gIME.Appearance.compColorTargetConv,
        0x000000FF);
    FABLE_LOAD_IME_COLOUR(
        "CandColorConverted",
        gIME.Appearance.compColorConverted,
        0x0000FF00);
    FABLE_LOAD_IME_COLOUR(
        "CandColorTargetNotConv",
        gIME.Appearance.compColorTargetNotConv,
        0x00FF0000);
    FABLE_LOAD_IME_COLOUR(
        "CandColorInputErr",
        gIME.Appearance.compColorInputErr,
        0x00FF0000);
    FABLE_LOAD_IME_COLOUR(
        "CandColorText",
        gIME.Appearance.candColorText,
        0);

#undef FABLE_LOAD_IME_COLOUR

    context.Transfer<bool>(
        "CancelOnOKClick",
        gIME.CancelOnOKClick,
        true);
    context.Transfer<bool>(
        "EnableIME",
        gIME.EnableIME,
        false);
}
