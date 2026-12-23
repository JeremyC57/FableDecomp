// CEngineScreenEffectColourFilter::`scalar deleting destructor'(unsigned int) -- run the destructor, then free the object when flag bit 0 is set
// Leaf: ??_GCEngineScreenEffectColourFilter@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B5BB00, 30 bytes, thiscall, `ret 4`.
// Identity (proven, chunk c671): slot 0 of vtable 0x012A25CC; Ego_r.pdb name set; calls ~CEngineScreenEffectColourFilter 0x00B5A0D0.
// Callees: CEngineScreenEffectColourFilter::~CEngineScreenEffectColourFilter 0x00B5A0D0 (??1CEngineScreenEffectColourFilter@@UAE@XZ), operator delete 0x00BFE9BC.
// Naming wave 16: landed as the CEngineScreenEffectColourFilter::ScalarDeletingDestructor (member stand-in)
//   calling CEngineScreenEffectColourFilter::Dtor(); re-authored on the proven compiler-generated ??_G (name-only: bytes unchanged).
#define FABLE_RETAIL_CENGINECOMPONENT
#include "engine/CEngineComponent.h"
class CCharString; class CEngineComponentRenderParams;
void __cdecl operator delete(void* p);                   // 0x00BFE9BC

class CEngineInit;

class CEngineScreenEffectColourFilter : public CEngineComponent {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ~CEngineScreenEffectColourFilter();
    virtual void Render(const CEngineComponentRenderParams &);
    virtual CCharString GetConsoleEnableFunctionName();
    virtual unsigned long PeekSceneFilterFlags() const;

public:
    CEngineScreenEffectColourFilter(const CEngineInit&);   // ??0CEngineScreenEffectColourFilter@@QAE@ABVCEngineInit@@@Z
};

// TU emitter: the PDB constructor (??0CEngineScreenEffectColourFilter@@QAE@ABVCEngineInit@@@Z) defined with an empty body emits the vtable and with it this
//   ??_G (the constructor body itself is its own row; not part of this graded body).
CEngineScreenEffectColourFilter::CEngineScreenEffectColourFilter(const CEngineInit&) { }
