// CThingCreatureBase::IsAnimCombinationAnim(long)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00662820, oracle length 42 bytes.
// Grade: landed -- byte-exact (MATCH/RELOCATION_MATCH) and behaviour PASS under the Linux lane
//        (Wine + DDK 13.10.4035 cl.exe, 2026-10-13); the lander's winning pragma, if any, heads the file.
//
// Retail bytes:  push esi ; mov esi,[esp+8] ; test esi,esi ; jle F ; call <display engine> ; mov eax,[eax+3Ch] ; push esi ; mov ecx,eax ; call <animation info> ; mov ecx,eax ; call C3DAnimationInfo::IsCombinationAnimation ; pop esi ; ret 4 ; F: xor al,al ; pop esi ; ret 4
// `this` is unused. A non-positive animation id is never a combination; otherwise the world (CThing::PeekWorld 0x004C7AB0) hands over its
// mesh data bank (PMainMeshBank, +0x3C), which resolves the id to a C3DAnimationInfo (0x00A242C0), and that info answers (0x00A23F00). No data members of the creature are touched.
//
// Lane feedback: needs the manager in a local (engine call before the argument push) AND the positive path
// as the fall-through with `return false` last. RELOCATION_MATCH.
// Leaf: ?IsAnimCombinationAnim@CThingCreatureBase@@QBE_NJ@Z
// Header port (HP7, 2026-11-29; item 2, gen_port.py): the row's local model `CThingCreatureBase_Methods` replaced by the shared header
//   engine/CThingCreatureBase.h (declaration line 676, opt-in FABLE_RETAIL_CTHINGCREATUREBASE + FABLE_RETAIL_CTHINGCREATUREBASE_UPDATEANIMATION); defined on the real class in
//   the Ego_r.pdb / FableWin.pdb spelling. Was ?IsAnimCombinationAnim@CThingCreatureBase_Methods@@QAE_NJ@Z, in self_symbols.tsv until C_NAMES2_5. Fields by offset: none.
//   Prerequisite includes (unknown types of the header alone): engine/CThing.h.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_UPDATEANIMATION
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_MESH_BANK
#define FABLE_RETAIL_CWORLD_PEEKMESHBANK
#define FABLE_RETAIL_CMESHDATABANK_PEEKANIMATION
#define FABLE_RETAIL_C3DANIMATIONINFO
#define FABLE_RETAIL_C3DANIMATIONINFO_BUILD
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CMESHDATABANKENTRY
#define FABLE_RETAIL_CMESHDATABANK_BASES
#define FABLE_RETAIL_CMESHDATABANK
#define FABLE_RETAIL_CBANKFILE_ENTRYQUERY
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CRESOURCE_RESOURCELIST
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CWorld.h"
#include "engine/CMeshDataBank.h"
#include "engine/C3DAnimationInfo.h"


bool CThingCreatureBase::IsAnimCombinationAnim(long animationId) const
{
    // Positive ids are resolved through the world's mesh data bank; the bank
    // local sequences the PeekWorld call ahead of the argument push (retail keeps the id in esi
    // and pushes it after that call). The false exit is the cold tail.
    if (animationId > 0) {
        const CMeshDataBank* bank = PeekWorld().PeekMeshBank();
        return bank->PeekAnimation(animationId)->IsCombinationAnimation();
    }
    return false;
}