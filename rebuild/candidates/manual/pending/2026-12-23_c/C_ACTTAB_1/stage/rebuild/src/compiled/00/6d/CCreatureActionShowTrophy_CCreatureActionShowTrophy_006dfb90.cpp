// Leaf: ??0CCreatureAction_ShowTrophy@@QAE@ABV0@@Z
// CCreatureAction_ShowTrophy::CCreatureAction_ShowTrophy(const CCreatureAction_ShowTrophy&) -- copy constructor: base CCreatureActionBase(other), own vtable, the trophy pointer, the state word and flag byte, the second intelligent pointer
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006DFB90, length 129 bytes (+ int3 padding).
// Callees: CCreatureActionBase::CCreatureActionBase(const CCreatureActionBase&) @ 0x0062EBC0, CBaseIntelligentPointer::CBaseIntelligentPointer
// @ 0x00A01B10, CBaseIntelligentPointer::GetPItem @ 0x00A01B50, CBaseIntelligentPointer::SetPItem @ 0x00A01B90 (twice each: the inline
// CIntelligentPointer copy constructor of the landed 0x0084C070 shape, vtable 0x01238C6C). Own vtable 0x0125F7B4.
// Shape: memberwise copy in declaration order; the second pointer sits at the unaligned +0xb5 (the class is packed to 1, see the
// constructor 0x006DF730), the flag byte is copied through cl. Each pointer member's address rides in ebx. `ret 4`.
#define FABLE_RETAIL_CCREATUREACTIONBASE_COPYCTOR
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#include "engine/CCreatureActionBase.h"
class CCreatureActionBase;
class CThing;

class CBaseObject;
class CBaseObjectPointer;
class CBaseIntelligentPointer {                       // vtable 0x0129C95C (Ego_r: vptr + PData, 8 bytes)
public:
    CBaseIntelligentPointer();                           // 0x00A01B10
    virtual ~CBaseIntelligentPointer();                  // 0x00A01C10
    CBaseObject* GetPItem() const;                       // 0x00A01B50
    void SetPItem(CBaseObject* item);                    // 0x00A01B90
private:
    CBaseObjectPointer* PData;                           // +0x04
};
template <class T> class CIntelligentPointer : public CBaseIntelligentPointer {         // vtable 0x01238C6C
public:
    CIntelligentPointer(const CIntelligentPointer& other) : CBaseIntelligentPointer() { SetPItem(other.GetPItem()); }

    T* GetPItem() const { return (T*)CBaseIntelligentPointer::GetPItem(); }
    void SetPItem(T* item) { CBaseIntelligentPointer::SetPItem((CBaseObject*)item); }
};


#pragma pack(push, 1)
class CCreatureAction_ShowTrophy : public CCreatureActionBase {   // vtable 0x0125F7B4; retail sizeof 0xbd
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual void Initialise();
    virtual void PerformAction();
    virtual void FinishAction();
    virtual CCreatureActionBase *Clone() const;
public:
    CIntelligentPointer<CThing> PTrophy;            // +0xa8 CIntelligentPointer<CThing>
    long TrophyState;                       // +0xb0
    unsigned char Shown;                    // +0xb4
    CIntelligentPointer<CThing> PTrophyObject;      // +0xb5 CIntelligentPointer<CThing> (unaligned)
    CCreatureAction_ShowTrophy(const CCreatureAction_ShowTrophy& other);
};
#pragma pack(pop)

CCreatureAction_ShowTrophy::CCreatureAction_ShowTrophy(const CCreatureAction_ShowTrophy& other)
    : CCreatureActionBase(other)
    , PTrophy(other.PTrophy)
    , TrophyState(other.TrophyState)
    , Shown(other.Shown)
    , PTrophyObject(other.PTrophyObject)
{
}