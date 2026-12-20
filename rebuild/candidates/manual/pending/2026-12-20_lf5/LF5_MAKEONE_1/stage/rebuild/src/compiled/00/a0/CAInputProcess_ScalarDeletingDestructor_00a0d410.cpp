// CAInputProcess::`scalar deleting destructor'(unsigned int) -- unregister from the manager, ~CBaseClass, optional delete
// Leaf: ??_GCAInputProcess@@UAEPAXI@Z
// Naming wave 27 (family c695): CInputProcessManager::RemoveInputProcess 0x00A0D780 is protected and takes the process by
//   reference (Ego_r.pdb ?RemoveInputProcess@CInputProcessManager@@IAEXAAVCAInputProcess@@@Z; chunk 695); CAInputProcess is its friend.
//   Was public by pointer (QAE ..PAV).
// Naming (naming wave 24): ~CBaseClassNonCopyable 0x0099A300 is protected virtual (Ego_r.pdb / FableWin.pdb ??1CBaseClassNonCopyable@@MAE@XZ, engine/CBaseClassNonCopyable.h).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A0D410, length 65 bytes (+ int3 padding).
// Callees: this class's virtual slot 3 through the vtable constant (`call [0129CA1Ch]`: a virtual
// call on `this` from an inline helper, bound to the vtable the destructor just stored),
// CInputProcessManager::RemoveInputProcess(CAInputProcess*) @ 0x00A0D780, CBaseClass::~CBaseClass
// @ 0x0099A300, operator delete @ 0x00BFE9BC when bit 0 of the flag is set.
// Vtable 0x0129CA10 CAInputProcess (rtti-vtables.tsv); PPlayerInterface is +0x4 (engine header).
// Shape: the manager pointer is loaded before the vtable store (scheduling); when it is set the
// slot-3 notification runs, the manager drops this process (the pointer re-read after the virtual
// call) and the pointer is nulled; then the base destructor and the deleting tail. The vtable
// (and this `??_G`) is emitted because the TU constructs the object (MakeOne); the destructor is
// `__forceinline` so its body sits inside the `??_G` (VC7.1 would otherwise emit `??1` out of line).
#include "fable_compiler.h"
class CAInputProcess;

class CInputProcessManager {
protected:                                               // Ego_r.pdb IAE (protected, by reference)
    void RemoveInputProcess(CAInputProcess& process);    // 0x00A0D780
    friend class CAInputProcess;                         // retail's ~CAInputProcess / RemoveFromInterface call it
};

struct CBaseClassNonCopyable {
    protected:
    virtual ~CBaseClassNonCopyable();           // slot 0; 0x0099A300 (called directly from the derived dtor)
    public:
};

class CAInputProcess : public CBaseClassNonCopyable { public:
    CInputProcessManager* PPlayerInterface;     // +0x04
    void* InputProcessListPos[3];               // +0x08 CLinkedListPosition
    FABLE_FORCEINLINE virtual ~CAInputProcess()
    {
        if (PPlayerInterface != 0) {
            NotifyRemoved();
            PPlayerInterface->RemoveInputProcess(*this);
            PPlayerInterface = 0;
        }
    }
    virtual void v01();
    virtual void v02();
    virtual void OnRemovedFromManager();        // slot 3 (+0xc)
    // A virtual call written directly in the destructor body is devirtualised by the front end
    // (a plain `call`); inside an inline helper the optimizer forwards the vtable just stored and
    // reads the slot from the constant: `call dword ptr [vtable+0Ch]`, retail's form.
    void NotifyRemoved() { OnRemovedFromManager(); }
};

// VC7.1 emits a class's vtable (and the deleting destructor it references) in every translation
// unit that constructs the object; this helper is that construction, nothing more.
// LF5 (link-first, LF5_MAKEONE_1): MakeOne is file-local (anonymous namespace). It was an external ?MakeOne@@YAPAXXZ that 204 landed rows
//   defined strongly (group-1 collision, LNK2005); the object is unchanged but for that helper's name (objeq under the ?A0x rename).
namespace {
void* MakeOne()
{
    return new CAInputProcess;
}
}