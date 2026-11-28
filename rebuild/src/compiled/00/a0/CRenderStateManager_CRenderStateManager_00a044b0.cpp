// CRenderStateManager::~CRenderStateManager() -- store this class's vtable, clear the global render-state-manager pointer and the device pointer, then run the CBaseClassNonCopyable base destructor (tail jump)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A044B0, length 21 bytes.
// Leaf: ??1CRenderStateManager
// Retail bytes:  xor eax,eax ; mov dword ptr [ecx],offset CRenderStateManager::`vftable' ; mov [013CB508h],eax ;
//                mov [ecx+4],eax ; jmp CBaseClassNonCopyable::~CBaseClassNonCopyable
// Vtable 0x0129C978 is CRenderStateManager (rtti-vtables.tsv); 0x013CB508 is the render-state-manager singleton pointer
// (landed CRenderStateManager scalar deleting destructor 0x00A07980 inlines exactly this body); +0x04 is PD3DDevice
// (engine/CRenderStateManager.h). Callee: CBaseClassNonCopyable::~CBaseClassNonCopyable @ 0x0099A300 (tail jump).
// Model: a polymorphic local model (the generated header holds the vptr as a plain word). The destructor is declared
// virtual as in retail; the `Leaf` selects the plain destructor `??1` over the deleting one.
struct IDirect3DDevice9;
class CRenderStateManager;

// Naming (NF481 gen): 0x013CB508 ?StateManager@CRenderStateCaptureBlock@@0PAVCRenderStateManager@@A (was ?g_pRenderStateManager@@3PAVCRenderStateManager@@A, DATA)
class CRenderStateManager;  // NF481: forward declaration
class CRenderStateCaptureBlock { friend class ::CRenderStateManager; private: static CRenderStateManager * StateManager; };  /* NF481: PDB declaration (bodiless, r3) */   // 0x013CB508

struct CBaseClassNonCopyable {
protected:
    virtual ~CBaseClassNonCopyable();   // slot 0 (retail scalar deleting dtor; was placeholder v00); 0x0099A300
public:
};

class CRenderStateManager : public CBaseClassNonCopyable { public: // vtable 0x0129C978
    IDirect3DDevice9* PD3DDevice;                    // +0x04
    virtual ~CRenderStateManager();
};

CRenderStateManager::~CRenderStateManager()
{
    CRenderStateCaptureBlock::StateManager = 0;
    PD3DDevice = 0;
}