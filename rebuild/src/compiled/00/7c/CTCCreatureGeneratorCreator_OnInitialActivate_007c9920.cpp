// CTCCreatureGeneratorCreator::OnInitialActivate() -- resolve the saved generator UID into the generator pointer (then forget the UID and the generated flag); a generator that is still alive is killed and the pointer cleared
// Leaf: ?OnInitialActivate@CTCCreatureGeneratorCreator@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007C9920, 204 bytes (plain `ret`; 8-byte frame = the intelligent-pointer temporary).
// Callees: CTCBase::GetThingManager() @ 0x00686AE0, CThingManager::GetPThingWithUID(__int64) @ 0x0051ED80, CBaseIntelligentPointer
// ctor @ 0x00A01B10 / GetPItem @ 0x00A01B50 / SetPItem @ 0x00A01B90 / dtor @ 0x00A01C10 (CIntelligentPointer<CThing> vtable
// 0x01238C6C), CTCCreatureGeneratorCreator::IsGeneratorAlive() @ 0x007C98A0 (landed), CThing::Kill(bool) @ 0x004C9B80.
// Layout: as the landed IsGeneratorAlive (Ego_r.pdb): Generated +0x10, PGenerator +0x11 (unaligned: the intelligent-pointer
// classes are `pack(1)`), GeneratorUID +0x20 (ulong64; the class derives from a CTCBase struct so the vptr is not padded).
// Shape: `GeneratorUID > 0` on the unsigned 64-bit value (high word `ja`, low word `jbe`), both halves reused as the call's
// pushes; each assignment builds a CIntelligentPointer temporary (base ctor, vtable, SetPItem) copied in by the inline
// operator= (GetPItem() into a local first, so the member address is formed after it) and destroyed through the base dtor; Kill's argument is pushed before GetPItem.
#include "engine/CThing.h"
class CThingManager { public:
    CThing* GetPThingWithUID(unsigned __int64 uid);               // 0x0051ED80
};
#pragma pack(push, 1)
class CBaseObject;
class CBaseObjectPointer;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#include "engine/CIntelligentPointer.h"

#pragma pack(pop)
// NF483 class port (2026-11-28, route B / R482-1): the base is the shared CTCBase (its engine header under the landed define
// block below, copied from the landed includer 00/75/CTCCameraPointDefinitionBase_CTCCameraPointDefinitionBase_0075c180.cpp), replacing this row's stand-in `CTCBase`; CTCCreatureGeneratorCreator stays the row's local
// retail-offset model, now derived from it, so its override is virtual (the Ego_r / FableWin U spelling of the self).
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"
struct CTCCreatureGeneratorCreator : CTCBase {
    long                FrameToRegenerate;              // +0x0c
    bool                Generated;                      // +0x10
    CIntelligentPointer<CThing> PGenerator;                     // +0x11
    unsigned __int64    GeneratorUID;                   // +0x20
    protected:
    bool IsGeneratorAlive() const;
    public:
                            // 0x007C98A0
    void OnInitialActivate();
};

void CTCCreatureGeneratorCreator::OnInitialActivate()
{
    if (GeneratorUID > 0) {
        PGenerator = CIntelligentPointer<CThing>(GetThingManager().GetPThingWithUID(GeneratorUID));
        GeneratorUID = 0;
        Generated = false;
        if (IsGeneratorAlive()) {
            PGenerator.Get()->Kill(false);
            PGenerator = CIntelligentPointer<CThing>(0);
        }
    }
}