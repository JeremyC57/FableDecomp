// CRenderTarget::CRenderTarget() -- default constructor.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009F9CD0, length 43 bytes.
// Manifest label "CAIStateGroup_HoverHornetQueen" is propagated; the vtable stored at +0, 0x0129C800, is
// CRenderTarget and the one stored at +4 and +0x14, 0x0122F84C, is CSurface (rtti-vtables.tsv): the
// render target embeds two surfaces (colour and depth). Callee: CBaseClass::CBaseClass @ 0x0099A2D0.
//
// Shape: base ctor, own vtable, then the two embedded CSurface members at +4 and +0x14 constructed
// inline (vtable, two null pointers each; the fourth dword of each surface is not initialised). The
// scheduler shares one zero register and one vtable register across both. Member names are descriptive.
#include "engine/CBaseClass.h"                         // CBaseClass() 0x0099A2D0, ~CBaseClass 0x0099A2E0 (slot 0), implicit copy

struct IDirect3DSurface9;

class CSurface { public:                               // vtable 0x0122F84C, 0x10 bytes; engine/CSurface.h member names
    IDirect3DSurface9* PD3DSurface;             // +0x04
    unsigned long AllocationSource;             // +0x08
    void* PAllocatedMemory;                     // +0x0c (uninitialised here)
    CSurface() : PD3DSurface(0), AllocationSource(0) { }
    void Uninitialise();                        // 0x009F2E20
    virtual ~CSurface() { Uninitialise(); }     // ??_G 0x0041C9C0
};

class CRenderTarget : public CBaseClass { public:      // destructor implicit: ??_G 0x009FBD00 stores no table of its own
    CSurface m_colour;                          // +0x04
    CSurface m_depth;                           // +0x14
    CRenderTarget();
};

namespace {
// Fidelity: scaffolding, not retail; VC7.1 expands an implicit destructor in ??_G (0x009FBD00, 60 bytes) only when the unit also uses it directly.
template <class T> void DestroyDirectly(T* object) { object->T::~T(); }
template void DestroyDirectly<CRenderTarget>(CRenderTarget*);
}

CRenderTarget::CRenderTarget()
    : CBaseClass()
    , m_colour()
    , m_depth()
{
}
