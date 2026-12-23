// CEngine::AddRenderLayer(CEngineLayerRenderer* layer) -- reports "Engine: Add Render Layer" to the progress display, appends the layer to the engine's render-layer list and returns it
// Leaf: ?AddRenderLayer@CEngine@@AAEAAVCEngineLayerRenderer@@PAV2@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B262C0, length 116 bytes, `ret 4`.
// Signature from Ego_r.pdb: ?AddRenderLayer@CEngine@@AAEAAVCEngineLayerRenderer@@PAV2@@Z (private; returns the layer by
//   reference). Callers: CEngine::Initialise @ 0x00B26360, each result feeding CEngineLayerRenderer::AddComponent (0x00B2AC80).
// Callees: CCharString::CCharString(const char*, long = -1) @ 0x0099EBF0, NProgressDisplay::DisplayProgress(const
//   CCharString&, float, bool, bool) @ 0x009E9F40 (__fastcall: text in ecx, the first bool in dl, the float and the second
//   bool on the stack), CCharString::~CCharString @ 0x0099EAE0, vector<CEngineLayerRenderer*>::_M_insert_overflow @ 0x00B29470.
// Shape: the literal reaches DisplayProgress through an implicit CCharString conversion temporary (re-addressed with `lea`
//   after its constructor, GOTCHAS wave 11/15) in the `push ecx` frame word; STLport push_back inlined on RenderLayers,
//   with the empty __true_type tag and x both addressed at the `layer` argument slot (same-TU noinline growth body that
//   never reads the tag); `return *layer` re-reads the argument on both paths.
// Model: engine/CEngine.h carries the PDB offsets (RenderLayers +0x168 behind three 16-byte PDB CArrays); retail CArray is
//   12 bytes and RenderLayers sits at +0x15C, so CEngine is modelled locally with the retail offset.
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE   // the growth path stays a call, its body visible in this TU as in retail
#include "engine/CArray.h"   // CArray over the STLport vector
class CCharString {
public:
    void* PString;
    CCharString(const char* text, long length = -1);       // 0x0099EBF0
    ~CCharString();                                         // 0x0099EAE0
};

namespace NProgressDisplay {
void __fastcall DisplayProgress(const CCharString& text, float progress, bool flag1, bool flag2);   // 0x009E9F40
}

class CEngineLayerRenderer;

class CEngine {
public:
    unsigned char                 _pad_0x000[0x15C];
    CArray<CEngineLayerRenderer*> RenderLayers;            // +0x15C (retail; PDB +0x168)
    CArray<void*>                 EngineComponents;        // +0x168 (retail; PDB +0x178)
    private:
    CEngineLayerRenderer& AddRenderLayer(CEngineLayerRenderer* layer);
    public:
};

CEngineLayerRenderer& CEngine::AddRenderLayer(CEngineLayerRenderer* layer)
{
    NProgressDisplay::DisplayProgress("Engine: Add Render Layer", -1.0f, false, false);
    RenderLayers.push_back(layer);
    return *layer;
}