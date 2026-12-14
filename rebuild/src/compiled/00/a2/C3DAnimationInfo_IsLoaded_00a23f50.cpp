// C3DAnimationInfo::IsLoaded()
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A23F50, oracle length 38 bytes.
// Grade: landed -- byte-exact (MATCH/RELOCATION_MATCH) and behaviour PASS under the Linux lane
//        (Wine + DDK 13.10.4035 cl.exe, 2026-10-13); the lander's winning pragma, if any, heads the file.
//
// Retail bytes:  mov eax,[ecx+0Ch] ; test eax,eax ; je F ; mov ecx,[eax+28h] ; test ecx,ecx ; jne T ; mov eax,[eax+30h] ; test eax,eax ; je F ; mov ecx,eax ; call <task finished?> ; test al,al ; je F ; T: mov al,1 ; ret ; F: xor al,al ; ret
// engine/C3DAnimationInfo.h (PDB): +0x0C CIVCountedPointer<CAnimationData>::Object Data_Object.
// Loaded when the animation data exists and either already holds its decoded animation (+0x28)
// or its pending async load task (+0x30) reports completion (0x009D54E0, __fastcall, bool).
//
// Lane feedback: one `&&`/`||` expression reproduces the shared true/false exits; separate early returns
// differ. RELOCATION_MATCH.
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   Call-surface view of C3DAnimationInfo::CAnimationData (counted pointee at this->Data_Object).
//   Loaded when the data block exists and either the decoded animation is present or its
//   async load task has finished. One expression => retail's shared `mov al,1` / `xor al,al`
//   exits; early returns duplicate the exits (34 bytes).
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/0070e2a0/respell/00a23f50 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?IsLoaded@C3DAnimationInfo@@QBE_NXZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CRESOURCE_RESOURCELIST
#define FABLE_RETAIL_CMESHDATABANKENTRY
#define FABLE_RETAIL_CMESHDATABANK_BASES
#define FABLE_RETAIL_CBANKFILE_ENTRYQUERY
#define FABLE_RETAIL_C3DANIMATIONINFO
#define FABLE_RETAIL_C3DANIMATIONINFO_ISLOADED
#define FABLE_RETAIL_CBANKFILEASYNCDATA_WATER
#include "engine/C3DAnimationInfo.h"
#include "engine/CBankFileAsyncData.h"
bool C3DAnimationInfo::IsLoaded() const {
    if (!Data.IsNull() && (!Data->SharedAnimation.IsNull() || (!Data->FileData.IsNull() && Data->FileData->IsFinished()))) return true;
    return false;
}
