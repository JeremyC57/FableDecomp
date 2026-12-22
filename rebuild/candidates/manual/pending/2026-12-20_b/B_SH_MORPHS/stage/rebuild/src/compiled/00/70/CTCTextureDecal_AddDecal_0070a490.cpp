// CTCTextureDecal::AddDecal(long decal, CCompositeBlendDesc& desc) -- allocate the next decal entry id, append {id, decal, blend desc} to the decal list, mark the component dirty, ask the parent thing for an appearance update and return the id
// Leaf: ?AddDecal@CTCTextureDecal@@QAEJJAAVCCompositeBlendDesc@@@Z
// Naming wave 31 (family srtf): 0x004C7590 is ?SetAsRenderedThisFrame@CThing@@QAEXK@Z (Ego_r.pdb block order at 0x004C9150 + FableWin.pdb; was the
//   invented ?ForwardToGraphicAppearance@CThing@@QAEXJ@Z)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0070A490, length 131 bytes (+ int3 padding). __fastcall, `ret 8`.
//         Ego_r.pdb: `?AddDecal@CTCTextureDecal@@QAEJJAAVCCompositeBlendDesc@@@Z`.
// Callees: CCompositeBlendDesc::CCompositeBlendDesc(const CCompositeBlendDesc&) @ 0x005BA48A (out of line, twice: into the
//          entry temporary and into the list node), malloc (CRT import thunk) @ 0x00BFEA0E (the 0x20-byte list node),
//          CThing forwarder @ 0x004C7590 (request 4, as the landed DeleteDecal 0x0070A430; the manifest
//          "CRenderTarget::DetachTarget" is propagated).
// Identity: the manifest label "CRenderTarget_EnqueueDecalUpdate" is descriptive; the landed caller CTCWound::CWound::
//           UpdateDecal (0x00757440) calls it as `AddDecal(long, CCompositeBlendDesc&)` and keeps the returned id.
// Layout (retail, as the landed constructor 0x0070A520 / ChangeDecal 0x0070A3E0 / DeleteDecal 0x0070A430): ParentThing +0x04
//         (CTCBase), Decals +0x0C (4-byte STLport list: the sentinel node), CurrentAllocEntryID +0x1C, Dirty +0x20. A list
//         node is {next, prev, CEntry}; CEntry (not in the PDB, 0x18 bytes) = {allocation id, decal, CCompositeBlendDesc}.
// Shape: `long id = CurrentAllocEntryID++;` then `Decals.push_back(CEntry(id, decal, desc))`: the entry temporary is built
//        in the frame (its desc through the out-of-line copy constructor), the STLport push_back -> insert(end(), x) reads
//        the sentinel before the node malloc, the placement copy keeps its null test, and the node is linked before the
//        sentinel with prev read into a local first. Dirty is set before the forwarder call; the id comes back in ebx.
// Recipe (chunk 422): the blend copy constructor, which receives the temporary's address, gets a same-TU
//        `auto_inline(off)` + `__declspec(noinline)` stand-in body; VC7.1 then treats the temporary's leading words as
//        uncaptured and loads id and decal before the first store of the node copy, as retail.
// B_SH_MORPHS (2026-12-22): the row-local models the notes above mention are replaced by the shared headers; 0x005BA48A is the shared CCompositeBlendDesc copy constructor, equal to its home.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CRGBCOLOUR
#define FABLE_RETAIL_CRGBCOLOUR_CURSOR_COPY_INLINE_PASS22
#define FABLE_RETAIL_CCOMPOSITEBLENDDESC_COPY_OWNER_PASS26
#define FABLE_RETAIL_CCOMPOSITEBLENDDESC_COPY_NOINLINE
#define FABLE_RETAIL_CTCTEXTUREDECAL
#include "engine/CThing.h"
#include "engine/CTCTextureDecal.h"

long CTCTextureDecal::AddDecal(long original_texture_index, CCompositeBlendDesc& blend)
{
    long id = CurrentAllocEntryID++;
    Decals.push_back(CEntry(id, original_texture_index, blend));
    Dirty = true;
    ParentThing->SetAsRenderedThisFrame(4);
    return id;
}
