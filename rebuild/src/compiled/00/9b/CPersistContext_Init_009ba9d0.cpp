// Grade: MATCH (2026-10-24, fixnames; test PASS)
// Fix (2026-10-24): `Mode = 0` written first keeps eax as the zero register so every pointer copy goes through edx (register-tie park resolved).
// CPersistContext::Init(CStringParser*, ErrorCallback, bool useDefaults, CDefinitionManager*, CSymbolMap*, CCharString* stringToClean) -- reset to a text-load context: Mode 0 with the parser, error callback, managers and the string to clean; the flags cleared
// Grade (parked, before the fix): DIFFER(ours v retail) -- 58v58/60v60 same instructions; retail copies each pointer argument through ONE register (edx: load, store, load, store), the lane interleaves two (eax/edx or ecx/edx) and schedules the zero register after the +0x10 store
// Leaf: ?Init@CPersistContext@@QAEXAAVCStringParser@@P6IXABVCCharString@@@Z_NPBVCDefinitionManager@@PBVCSymbolMap@@PAV3@@Z
// Flags: /O2 /Oy /W3
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009BA9D0, length 58 bytes (+ int3 padding).
// Callees: none. The catalog label "CPersistContext::CPersistContext" is propagated: the body does not return `this`
// (no `mov eax,ecx`; eax is the zero register), so it is the void Init that the real constructor @ 0x009BADD0 inlines.
// Shape: the five pointer members stored in layout order through edx, then one zero register (eax) for Mode, the
// useDefaults byte, and the bytes +0x15, +0x17, +0x16 (Finished before SingleTransfer); `ret 18h`.
// Layout: CPersistContext from the PDB (Ego_r.pdb, 0x2c bytes); no engine header exists, so a local model is used.
// CPersistContext (0x2c bytes, PDB layout Ego_r.pdb; no engine header, HAND_OWNED in engine/INDEX.tsv)
// NF556 (2026-11-30): onto engine/CPersistContext.h (FABLE_RETAIL_CPERSISTCONTEXT declares the parser Init, line 64; members +0x00..+0x18 as
//   the row's view): the self is the Ego_r.pdb / FableWin.pdb ?Init@CPersistContext@@QAEXAAVCStringParser@@P6IXABVCCharString@@@Z_NPBVCDefinitionManager@@PBVCSymbolMap@@PAV3@@Z
//   (parser by reference, the __fastcall error callback taking const CCharString&, const definition manager / symbol map); was the row-local
//   CPersistContext with pointer / cdecl stand-in parameter types.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CPARSEDITEM
#define FABLE_RETAIL_CSTRINGPARSER
#define FABLE_RETAIL_CPERSISTCONTEXT
#include "engine/CStringParser.h"
#include "engine/CPersistContext.h"

void CPersistContext::Init(CStringParser& parser, void (__fastcall* errorCallback)(const CCharString&), bool useDefaults,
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
