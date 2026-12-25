// CCreatureAction_PerformExpression::CCreatureAction_PerformExpression(CThingCreatureBase&, CThing*, const CDefPointer<const CExpressionDef>&, long, long, long, long)
//   -- start an expression: base action on the def's Animation, then (non-zero duration) the extendable "Into"/"ToOther" variants
// Retail: Fable.exe (TLC, VC7.1) @ 0x008430B0, 608 bytes, `ret 1Ch`. Vtable 0x012743DC (CCreatureAction_PerformExpression,
//   same store as the landed copy ctor 0x0084BD40); CIntelligentPointer<CThing> vtable 0x01238C6C.
// Callees: CDefStringTable::GetString(CDefString) 0x009D49B0 on the global table 0x013CA828, GetRandomLoadedAnim
//   (__fastcall) 0x006924B0, CCreatureActionBase ctor 0x00693B30, CCharString dtor 0x0099EAE0, CBaseIntelligentPointer
//   ctor/GetPItem/SetPItem 0x00A01B10/0x00A01B50/0x00A01B90, CDefString::operator!=(const char*) 0x005FA740,
//   CCreatureActionBase::SetAnimation 0x00693030.
// Layout: engine/CCreatureAction_PerformExpression.h is a flat PDB-offset view (base 0xb4); the retail CCreatureActionBase
//   is 0xa8 bytes (landed 0x0084BD40), so members sit at PDB - 0x0c. CExpressionDef: retail offsets are PDB - 4
//   (Animation +0x3c, AnimationInto +0x40, AnimationToOther +0x4c, AnimationToOtherInto +0x50, Extendable +0x84).
// Leaf: ??0CCreatureAction_PerformExpression@@QAE@AAVCThingCreatureBase@@PAVCThing@@ABV?$CDefPointer@$$CBVCExpressionDef@@@@JJJJ@Z
// Naming (NF541, 2026-11-30): Ego_r.pdb / FableWin.pdb, the spelling engine/CCreatureAction_PerformExpression.h declares (NF533-1); the
//   owner is a reference (was a pointer, forwarded only; R489-3). Was
//   ??0CCreatureAction_PerformExpression@@QAE@PAVCThingCreatureBase@@PAVCThing@@ABV?$CDefPointer@$$CBVCExpressionDef@@@@JJJJ@Z.
class CBaseObject;
class CThing;
class CThingCreatureBase;
class CAnimationEntry;

class CCharString { public:
    void* m_pData;
    ~CCharString();                                     // 0x0099EAE0
};

class CDefString { public:
    long TablePos;
    bool operator!=(const char* text) const;            // 0x005FA740
    operator CCharString() const;
};

class CDefStringTable { public:
    CCharString GetString(long index) const;             // 0x009D49B0 Ego_r/FableWin ?GetString@CDefStringTable@@QBE?AVCCharString@@J@Z (agentNF16)
};
extern CDefStringTable GDefStringTable;   // 0x013CA828 ?GDefStringTable@@3VCDefStringTable@@A (ESTABLISHED; naming wave 21)                // 0x013CA828
inline CDefString::operator CCharString() const { return GDefStringTable.GetString(TablePos); }

class CSoundPair { public:
    long FirstSound;
    long LastSound;
    CSoundPair() : FirstSound(0), LastSound(0) { }
};


struct CBaseIntelligentPointer {
    virtual ~CBaseIntelligentPointer();
    void* PData;
    CBaseIntelligentPointer();                          // 0x00A01B10
    CBaseObject* GetPItem() const;                      // 0x00A01B50
    void SetPItem(CBaseObject* item);                   // 0x00A01B90
};
template<class T> class CIntelligentPointer : public CBaseIntelligentPointer { public:
    CIntelligentPointer(T* item) { SetPItem((CBaseObject*)item); }
};

class CDefPointeeBase { public: virtual void VFunc00(); long RefCount; };
template<class T> class CDefPointer { public:
    T* Object;
    CDefPointer(const CDefPointer& o) : Object(o.Object) { if (Object) ++((CDefPointeeBase*)Object)->RefCount; }
    T* operator->() const { return Object; }
};

class CExpressionDef { public:
    unsigned char _head[0x3c];
    CDefString Animation;                               // +0x3c
    CDefString AnimationInto;                           // +0x40
    CDefString AnimationLoop;                           // +0x44
    CDefString AnimationOutOf;                          // +0x48
    CDefString AnimationToOther;                        // +0x4c
    CDefString AnimationToOtherInto;                    // +0x50
    unsigned char _mid[0x84 - 0x54];
    bool Extendable;                                    // +0x84
};

class CCreatureActionBase { public:
    virtual ~CCreatureActionBase();
    long _04;                                           // +0x04
    CIntelligentPointer<CThingCreatureBase> PCreature;  // +0x08
    long TotalTime;                                     // +0x10
    unsigned char _body[0xa8 - 0x14];
protected:
    static const CAnimationEntry& __fastcall GetRandomAnimFromName(const CThingCreatureBase& creature, const CCharString& name);   // 0x006924B0
public:
    CCreatureActionBase(CThingCreatureBase& owner, float duration, float fraction, const CAnimationEntry& entry,
                        const CSoundPair& sounds, long group, long priority);   // 0x00693B30
    protected:
    void SetAnimation(const CAnimationEntry& entry, float duration, float fraction);   // 0x00693030
    public:
    CThingCreatureBase* GetCreature() const { return (CThingCreatureBase*)PCreature.GetPItem(); }
};

class CCreatureAction_PerformExpression : public CCreatureActionBase { public:
    CDefPointer<const CExpressionDef> PExpressionDef;   // +0xa8
    CIntelligentPointer<CThing> PPerformToThing;        // +0xac
    long ExpressionItemDefIndex;                        // +0xb4
    bool EmoteIconAdded;                                // +0xb8
    bool ReplacedAction;                                // +0xb9
    bool Extended;                                      // +0xba
    bool ButtonHeld;                                    // +0xbb
    unsigned long SoundEffectID;                        // +0xbc
    long ExtraData1;                                    // +0xc0
    long ExtraData2;                                    // +0xc4
    virtual ~CCreatureAction_PerformExpression();
    CCreatureAction_PerformExpression(CThingCreatureBase& owner, CThing* performTo,
                                      const CDefPointer<const CExpressionDef>& def, long itemDefIndex,
                                      long duration, long extra1, long extra2);
};

CCreatureAction_PerformExpression::CCreatureAction_PerformExpression(CThingCreatureBase& owner, CThing* performTo,
        const CDefPointer<const CExpressionDef>& def, long itemDefIndex, long duration, long extra1, long extra2)
    : CCreatureActionBase(owner, (float)duration, 0.0f,
                          GetRandomAnimFromName(owner, def->Animation), CSoundPair(), 0, 0),
      PExpressionDef(def), PPerformToThing(performTo), ExpressionItemDefIndex(itemDefIndex), EmoteIconAdded(false),
      ReplacedAction(false), Extended(false), ButtonHeld(false), SoundEffectID(0), ExtraData1(extra1), ExtraData2(extra2)
{
    if (duration == 0.0f) {
        TotalTime = 0;
        return;
    }
    if (PExpressionDef->Extendable) {
        if (PPerformToThing.GetPItem() && PExpressionDef->AnimationToOtherInto != "") {
            SetAnimation(GetRandomAnimFromName(*GetCreature(), PExpressionDef->AnimationToOtherInto), -1.0f, 0.0f);
            Extended = true;
        } else if (PExpressionDef->AnimationInto != "") {
            SetAnimation(GetRandomAnimFromName(*GetCreature(), PExpressionDef->AnimationInto), -1.0f, 0.0f);
            Extended = true;
        } else {
            SetAnimation(GetRandomAnimFromName(*GetCreature(), PExpressionDef->Animation), -1.0f, 0.0f);
        }
    } else if (PPerformToThing.GetPItem() && PExpressionDef->AnimationToOther != "") {
        SetAnimation(GetRandomAnimFromName(*GetCreature(), PExpressionDef->AnimationToOther), -1.0f, 0.0f);
    }
}