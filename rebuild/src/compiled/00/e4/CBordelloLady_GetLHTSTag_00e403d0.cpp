// NScript::CV_BordelloScript::CBordelloLady::GetLHTSTag(const CCharString& suffix) -- build the lady's LHTS tag: prefix + Name + separator + suffix
// Leaf: ?GetLHTSTag@CBordelloLady@CV_BordelloScript@NScript@@AAE?AVCCharString@@ABV4@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00E403D0, length 79 bytes (+ int3 padding).
// Identity: Ego_r.pdb + FableWin.pdb ?GetLHTSTag@CBordelloLady@CV_BordelloScript@NScript@@AAE?AVCCharString@@ABV4@@Z; engine/CV_BordelloScript.h
//   (FABLE_RETAIL_CV_BORDELLOSCRIPT_CBORDELLOLADY) declares it at 0x00E403D0 and the landed caller CBordelloLady::Main 0x00E3EB10 binds it.
//   Was the local CBordelloLady model spelling ?GetLHTSTag@CBordelloLady@@QAE?AVCCharString@@ABV2@@Z (NF554, 2026-11-30: ported onto the
//   header with the landed sibling 0x00E3AC30's preamble).
// Callees (all __fastcall with the hidden result in ecx): operator+(const char*, const CCharString&) @ 0x0099F690, operator+(const CCharString&,
//   const char*) @ 0x0099F600, operator+(const CCharString&, const CCharString&) @ 0x0099F570; CCharString::~CCharString @ 0x0099EAE0 (x2).
// Globals: the two string literals @ 0x012E4430 (prefix, passed in edx) and @ 0x01244DB4 (separator).
// Layout: Name is the CCharString at +0x28 (engine header; Ego_r.pdb CBordelloLady: Name +40).
// Shape: one frame slot (`push ecx`) holds the first temporary; the second temporary is homed in the dead argument slot of `suffix`; the
//   final concatenation is built straight into the hidden return slot, and the two temporaries are destroyed in reverse order.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_CV_BORDELLOSCRIPT_CBORDELLOLADY
#define FABLE_RETAIL_CCHARSTRING_CONCAT_STRING
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CRGBColour.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CV_BordelloScript.h"

CCharString NScript::CV_BordelloScript::CBordelloLady::GetLHTSTag(const CCharString& suffix)
{
    return "TEXT_QST_B13_" + Name + "_" + suffix;
}
