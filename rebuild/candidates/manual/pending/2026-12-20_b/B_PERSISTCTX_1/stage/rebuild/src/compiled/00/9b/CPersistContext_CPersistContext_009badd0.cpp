// Grade: MATCH (2026-10-24, fixnames; test PASS)
// CPersistContext::CPersistContext(CStringParser*, ErrorCallback, bool useDefaults, CDefinitionManager*, CSymbolMap*, CCharString* stringToClean) -- text-load context: Mode 0 with the parser, error callback, managers and the string to clean; the flags cleared
// Fix (2026-10-24): `Mode = 0` written first keeps eax/ecx as the zero register so every pointer copy goes through edx (the 0x009BA9D0 form).
// Grade (parked, before the fix): DIFFER(ours v retail) -- 58v58/60v60 same instructions; retail copies each pointer argument through ONE register (edx: load, store, load, store), the lane interleaves two (eax/edx or ecx/edx) and schedules the zero register after the +0x10 store
// Leaf: ??0CPersistContext@@QAE@AAVCStringParser@@P6IXABVCCharString@@@Z_NPBVCDefinitionManager@@PBVCSymbolMap@@PAV2@@Z
// Flags: /O2 /Oy /W3
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009BADD0, length 60 bytes (+ int3 padding).
// Callees: none -- the out-of-line Init (same six arguments) @ 0x009BA9D0 is inlined.
// Shape: `mov eax,ecx` (returns this), the five pointer members stored in layout order through edx, then one zero
// register (ecx) for Mode, the useDefaults byte, and the bytes +0x15, +0x17, +0x16 (Finished before SingleTransfer);
// `ret 18h`.
// Layout: CPersistContext from the PDB (Ego_r.pdb, 0x2c bytes), engine/CPersistContext.h.
// Name (B_PERSISTCTX_1, link-first group 2): Ego_r.pdb / FableWin.pdb ??0CPersistContext@@QAE@AAVCStringParser@@P6IXABVCCharString@@@Z_NPBVCDefinitionManager@@PBVCSymbolMap@@PAV2@@Z
//   (parser by reference, a __fastcall error callback taking const CCharString&, const managers), the spelling its caller 0x009AE150 already binds;
//   the row was a local model with pointer / __cdecl parameters (its own self spelling). Moved onto the shared header, which declares this constructor.
#include <new>
#include "engine/CPersistContext.h"

// The out-of-line Init (0x009BA9D0, same six arguments) is inlined here: its stores, in its order.
// Home form (a) (rule 3, B_PERSISTCTX_1): retail's CPersistContext.cpp expands this constructor in place in TransferSubComponentLoadText
//   0x009BBCC0 and TransferVectorOfSubComponentsLoadText 0x009BC120 (same-TU bodies there, which also emit a pick-any copy), so the home is
//   an inline body emitted as this row's pick-any COMDAT by the helper below (comdat_cmp IDENTICAL to those copies).
inline CPersistContext::CPersistContext(CStringParser& parser, void (__fastcall* errorCallback)(const CCharString&), bool useDefaults,
                                 const CDefinitionManager* definitionManager, const CSymbolMap* symbolMap, CCharString* stringToClean)
{
    Mode = MODE_LOAD_TEXT;
    PDefinitionManager = definitionManager;
    PSymbolMap = symbolMap;
    PParser = &parser;
    ErrorCallback = errorCallback;
    PStringToClean = stringToClean;
    UseDefaults = useDefaults;
    UseCRCCheck = false;
    Finished = false;
    SingleTransfer = false;
}
namespace {   // Fidelity: scaffolding, not retail (emits the inline constructor as this row's COMDAT)
#pragma inline_depth(0)
template<int N> struct CEmitPersistContextParserCtor {
    static void Construct(void* p, CStringParser& parser, void (__fastcall* errorCallback)(const CCharString&), bool useDefaults,
                          const CDefinitionManager* definitionManager, const CSymbolMap* symbolMap, CCharString* stringToClean)
    { ::new(p) CPersistContext(parser, errorCallback, useDefaults, definitionManager, symbolMap, stringToClean); }
};
template struct CEmitPersistContextParserCtor<0>;
#pragma inline_depth()
}
