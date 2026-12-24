// CTCSoundPlayer::CTCSoundPlayer(CThing* parent) -- thing-component base, null attached-emitter pointer, two empty strings, zero clip distance and material index
// Leaf: ??0CTCSoundPlayer@@QAE@AAVCThing@@@Z
// Ported 2026-11-16 onto the shared engine/CTCBase.h: the local base model CTCBase (which bound ??0CTCBase@@QAE@PAVCThing@@@Z to 0x00686800) is gone;
//   the base call is ??0CTCBase@@QAE@AAVCThing@@@Z and this constructor takes CThing& as Ego_r.pdb and FableWin.pdb spell it (??0CTCSoundPlayer@@QAE@AAVCThing@@@Z).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0066AC80, length 81 bytes.
// Callees: CTCBase::CTCBase(CThing&) @ 0x00686800, CBaseIntelligentPointer::CBaseIntelligentPointer() @ 0x00A01B10,
// CBaseIntelligentPointer::SetPItem @ 0x00A01B90, CCharString::CCharString() @ 0x0099E4B0 (twice).
// Vtables: 0x0125B1C4 = CTCSoundPlayer, 0x0125B1B8 = CIntelligentPointer (rtti-vtables.tsv).
// Layout: Ego_r.pdb CTCSoundPlayer (0x24 bytes): PAttachedEmitter (CIntelligentPointer<CThingSoundEmitter>) +0x0c,
// VoiceName +0x14, ExtraTag +0x18, AnimCriteriaClipDistance (short) +0x1c, LastMaterialIndex +0x20.
// Shape: the derived vtable store comes before the member constructors; the intelligent pointer is built by an
// inline converting constructor from a null pointer (base constructor, own vtable, SetPItem(0)).
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"                     // CTCBase(CThing&) 0x00686800 ??0CTCBase@@QAE@AAVCThing@@@Z
class CCharString; enum ETCInterfaceType;
class CThing;
class CBaseObject;
class CThingSoundEmitter;

class CBaseObjectPointer;
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"                                // CCharString() 0x0099E4B0, ~CCharString 0x0099EAE0
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"                  // ~CBaseIntelligentPointer 0x00A01C10
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#include "engine/CThingSoundEmitter.h"



class CTCSoundPlayer : public CTCBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual bool HasFrameUpdate() const;
    virtual void FrameUpdate();
    virtual void BulletTimeFrameUpdate();
    virtual void OnInitialActivate();
 public:
    CIntelligentPointer<CThingSoundEmitter> PAttachedEmitter;                   // +0x0c
    CCharString         VoiceName;                          // +0x14
    CCharString         ExtraTag;                           // +0x18
    short               AnimCriteriaClipDistance;           // +0x1c
    long                LastMaterialIndex;                  // +0x20
    CTCSoundPlayer(CThing& parent);
};

CTCSoundPlayer::CTCSoundPlayer(CThing& parent)
    : CTCBase(parent)
    , PAttachedEmitter(0)
    , AnimCriteriaClipDistance(0)
    , LastMaterialIndex(0)
{
}