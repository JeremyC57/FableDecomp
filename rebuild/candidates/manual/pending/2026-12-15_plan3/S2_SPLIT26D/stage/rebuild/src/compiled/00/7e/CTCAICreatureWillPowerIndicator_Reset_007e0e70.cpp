// CTCAICreatureWillPowerIndicator::Reset(float) -- restart the recharge timer (a negative time means the def's RechargeTime, 5 s without a def) and kill the power-up emitter
// Leaf: ?Reset@CTCAICreatureWillPowerIndicator@@QAEXM@Z
// Naming wave 18: the global stand-in g_FramesPerSecond (0x01375550) is the protected static long CMainGameComponent::ConstantFPS, read through the
//   inline static accessor GetConstantFPS() as retail code outside the class does (name-only: the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007E0E70, length 168 bytes (+ int3 padding).
// Callees: CDefClassBase::GetSubDef<CAICreatureWillPowerIndicatorDef> @ 0x007E1230 (on the thing's def, +0x70),
// the def's virtual Delete (slot 1) when its reference count drops to zero, __ftol2 @ 0x00BFEA70,
// CBaseIntelligentPointer::GetPItem @ 0x00A01B50, CThing::Kill(bool) @ 0x004C9B80.
// Globals: 0.0f pool 0x0122DEDC, the frames-per-second counter 0x01375550.
// Layout = Ego_r.pdb CTCAICreatureWillPowerIndicator (36 bytes): CTCBase {vptr, ParentThing +4, flags +8},
// PoweredUp +0xC, Timer +0x10, ResetCount +0x14, ShowEffect +0x18, PEmitter +0x19 (unaligned: the intelligent
// pointer is declared packed). CAICreatureWillPowerIndicatorDef::RechargeTime is +0x28.
// Shape: the time parameter itself is overwritten with the def value (`mov [esp+0Ch],ecx`); the def is released
// by an inline holder taken from the out pointer once, so its object stays in eax on both arms (the null-def
// arm knows it is zero); `(long)(time * fps)` loads the integer global first; the emitter test is the inline
// IsThingAlive (GetPItem, null test, Dead bit 0x91) before the third GetPItem call for Kill(true).
// Name fix (PLAN3 S2_SPLIT26D): the callee 0x007E1230 is Ego_r.pdb / FableWin.pdb
//   ??$GetSubDef@VCAICreatureWillPowerIndicatorDef@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBVCAICreatureWillPowerIndicatorDef@@@@@Z (was the
//   row-local ?GetSubDef@CDefClassBase@@QBE_NPAV?$CDefPointer@VCAICreatureWillPowerIndicatorDef@@@@@Z with a same-TU stand-in body over a made-up
//   FindDef callee). The def side moves onto the shared engine/CAICreatureWillPowerIndicatorDef.h (VIRTUAL_MODEL, RechargeTime +0x28, and the
//   inline StatGetTypeName under ..._TYPENAME_INLINE), CThingBaseDef.h and CDefinitionManager.h, whose visible noinline
//   FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY does the stand-in's job (the def slot does not escape); its pick-any COMDAT is object-identical to the
//   home 0x007E1230's. The CDefPointer destructor is the landed hand release (null test, decrement, slot-1 Delete). The CThing / CTCAICreature...
//   models stay as landed, with the +0x70 word typed CDefPointer<const CThingBaseDef> (CThing.h's member type).
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CAICREATUREWILLPOWERINDICATORDEF_VIRTUAL_MODEL
#define FABLE_RETAIL_CAICREATUREWILLPOWERINDICATORDEF_TYPENAME_INLINE
#include "fable_string.h"
#include "engine/CThingBaseDef.h"
#include "engine/CAICreatureWillPowerIndicatorDef.h"
#include "engine/CDefinitionManager.h"

class CThing { public:
    unsigned char _pad00[0x91];
    unsigned char Flags91;                      // +0x91 bit 0 Dead
    bool IsDead() const { return (Flags91 & 1) != 0; }
    void Kill(bool immediately);                // 0x004C9B80
};
#pragma pack(push, 1)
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
template <class T> class CIntelligentPointer : public CBaseIntelligentPointer {
public:
    T* GetPItem() const { return (T*)CBaseIntelligentPointer::GetPItem(); }
    void SetPItem(T* item) { CBaseIntelligentPointer::SetPItem((CBaseObject*)item); }
};
#pragma pack(pop)
inline bool IsThingAlive(const CIntelligentPointer<CThing>& p) { return p.GetPItem() && !p.GetPItem()->IsDead(); }

struct CThingWithDef {
    unsigned char  _pad00[0x70];
    CDefPointer<const CThingBaseDef> PBaseDef;          // +0x70 (retail; CThing.h's member type)
};
class CMainGameComponent {
protected:
    static long ConstantFPS;                             // 0x01375550 ?ConstantFPS@CMainGameComponent@@1JA (protected static)
public:
    static long __fastcall GetConstantFPS() { return ConstantFPS; }   // Ego_r / FableWin ?GetConstantFPS@CMainGameComponent@@SIJXZ (inline)
};

class CTCAICreatureWillPowerIndicator {
public:
    virtual void v00();
    CThingWithDef* ParentThing;                 // +0x04
    unsigned char  _flags08[4];                 // +0x08 CTCBase flags
    bool  PoweredUp;                            // +0x0c
    long  Timer;                                // +0x10
    long  ResetCount;                           // +0x14
    bool  ShowEffect;                           // +0x18
    CIntelligentPointer<CThing> PEmitter;           // +0x19
    void Reset(float time);
};

void CTCAICreatureWillPowerIndicator::Reset(float time)
{
    if (time < 0.0f) {
        CDefPointer<const CAICreatureWillPowerIndicatorDef> def;
        const CThingBaseDef* thingDef = ParentThing->PBaseDef.Get();
        if (thingDef != 0 && thingDef->GetSubDef(&def))
            time = def->RechargeTime;
        else
            time = 5.0f;
    }
    Timer = (long)(time * CMainGameComponent::GetConstantFPS());
    PoweredUp = false;
    ++ResetCount;
    if (IsThingAlive(PEmitter))
        PEmitter.GetPItem()->Kill(true);
}