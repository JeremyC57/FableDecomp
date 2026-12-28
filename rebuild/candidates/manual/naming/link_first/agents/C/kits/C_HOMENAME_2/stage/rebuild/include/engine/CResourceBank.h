#ifndef FABLE_ENGINE_CRESOURCEBANK_H
#define FABLE_ENGINE_CRESOURCEBANK_H
// Retail layout (hand-written, chunk 712; no generated header existed). RTTI .?AVCResourceBank@@ : CBaseClassNonCopyable :
// CBaseClass (Fable.exe COL of vtable 0x0129C814, one slot: the scalar deleting dtor 0x009FC750). Members = Ego_r.pdb
// CResourceBank (0x7c, no STL container, so the offsets are retail's): ResourceList (CResourceList, 0x3c) +0x04, LoadingQueue
// (CResourceList) +0x40. Retail check: FrameEnd 0x009FC430 increments ResourceList.CurrentFrame (+0x30 = +0x04 + 0x2c) and
// LoadingQueue.CurrentFrame (+0x6c = +0x40 + 0x2c) and zeroes both UnloadedThisFrame (+0x3c / +0x78); ProcessLoadingQueue
// 0x009FC410 works on `this + 0x40`; the four banks of CMeshDataBank sit 0x7c apart (+0x170 / +0x1ec / +0x268 / +0x2e4).
// Member functions: the Ego_r.pdb / FableWin.pdb set (QAE; the dtor UAE). Retail addresses where known.
#include <stddef.h>
#include "rebuild_abi.h"
#include "engine/CBaseClassNonCopyable.h"
#include "engine/CResourceList.h"

class CResource;

class CResourceBank : public CBaseClassNonCopyable {
public:
#ifdef FABLE_RETAIL_C3DANIMATIONINFO_BUILD
// Retail opt-in (Codex pass19): original Ego_r/FableWin types and donor calls; native animation rows 00a24d70/00a26ad0. See NAMING_EVIDENCE.md.
    CResourceList& GetResourceList(){return ResourceList;}
#endif
    CResourceBank();                                                     // ??0CResourceBank@@QAE@XZ
    virtual ~CResourceBank();                                            // slot 0 (scalar deleting 0x009FC750)
    void AddResource(CResource& resource);                               // ?AddResource@CResourceBank@@QAEXAAVCResource@@@Z
    void RemoveResource(CResource& resource);                            // ?RemoveResource@CResourceBank@@QAEXAAVCResource@@@Z
    void AddToLoadingQueue(CResource& resource);                         // ?AddToLoadingQueue@CResourceBank@@QAEXAAVCResource@@@Z
    void ProcessLoadingQueue(bool flag, double time);                    // 0x009FC410 ?ProcessLoadingQueue@CResourceBank@@QAEX_NN@Z
#ifdef FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#ifdef FABLE_RETAIL_CRESOURCEBANK_CURRENTFRAME_DIRECT
    // Opt-in (chunk 2048): FableWin.pdb ?GetCurrentFrame@CResourceBank@@QBEKXZ is 9 instructions / 17 bytes = the member read directly
    // (FableWin.pdb debug size reproduced by plain VC7.1 /Od of this text: /opt/fable_lane/tools/fwsize.py); through CResourceList::GetCurrentFrame it is 10 / 22.
    unsigned long GetCurrentFrame() const {return ResourceList.CurrentFrame;}
#else
    unsigned long GetCurrentFrame() const {return ResourceList.GetCurrentFrame();}
#endif
#endif
    void FrameEnd();                                                     // 0x009FC430 ?FrameEnd@CResourceBank@@QAEXXZ
#ifdef FABLE_RETAIL_CRESOURCEBANK_ABORTING
    // Opt-in (row 0x009FC250): the member in all three PDBs, private; the function in FableWin.pdb and Ego_d.pdb, expanded in Fable.exe.
    static bool FABLE_FASTCALL IsResourceAbortingEnabled() { return ResourceAbortingEnabled; }
private:
    static bool ResourceAbortingEnabled;                                 // 0x01396C5C
public:
#endif
    CResourceList ResourceList;                                          // +0x04
    CResourceList LoadingQueue;                                          // +0x40
};
FABLE_STATIC_ASSERT_AT(42, sizeof(CResourceBank) == 0x7c);
FABLE_STATIC_ASSERT_AT(43, offsetof(CResourceBank, ResourceList) == 0x4);
FABLE_STATIC_ASSERT_AT(44, offsetof(CResourceBank, LoadingQueue) == 0x40);

#endif // FABLE_ENGINE_CRESOURCEBANK_H
