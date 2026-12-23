#ifndef FABLE_ENGINE_CTCCREATUREEXPRESSION_H
#define FABLE_ENGINE_CTCCREATUREEXPRESSION_H
// New shared header (w22 agent2007, row 0x00665860 CThingCreatureBase::UpdateAnimation): the creature facial-expression component,
// interface TCI_CREATURE_EXPRESSION (12: UpdateAnimation tests bit 12 of +0x20 and looks up key 0x0C). RTTI .?AVCTCCreatureExpression@@ :
// CTCBase. Methods: Ego_r.pdb / FableWin.pdb ?Update@CTCCreatureExpression@@QAEXAAVCAnimateThing@@ABVCAnimateThingUpdate@@@Z (out of
// line in retail at 0x00729200). Members are not modelled (the row only calls Update). Needs FABLE_RETAIL_CTCBASE.
#include "engine/CTCBase.h"
#include "engine/ETCInterfaceType.h"
class CAnimateThing;
class CAnimateThingUpdate;
#ifdef FABLE_RETAIL_CREATURE_EXPRESSION_PASS33
#include "stlport/fable_containers.h"
#endif
class CTCCreatureExpression : public CTCBase {
#ifdef FABLE_RETAIL_CREATURE_EXPRESSION_PASS33
protected:
    // Ego_r CExpressionState 20 bytes. Retail STLport list at +0C, bool at +10.
    class CExpressionState {
    public:
        long AnimIndex;
        float MaxWeight, Weight, OldWeight;
        bool Primary;
        unsigned char Stage;
        void Update(float time);
    };
    std::list<CExpressionState> ExpressionStates;
    bool Blinking;
    void UpdateBlinking(CAnimateThing&, const CAnimateThingUpdate&);
#endif
public:
#ifdef FABLE_RETAIL_CTCCREATUREEXPRESSION_CTOR_DECL
    // Opt-in (B6): the constructor and the class's own virtuals, declared only, so that an object with the class table 0x012665CC has every slot.
    CTCCreatureExpression(CThing& owner);                                       // 0x00729360
    virtual bool HasFrameUpdate() const;                                        // slot 8, 0x007299F0
    virtual void FrameUpdate();                                                 // slot 9, 0x007294A0
    virtual ETCInterfaceType GetInterfaceType() const;                          // slot 21, 0x007299C0
    virtual CCharString GetClassTypeName() const;                               // slot 22, 0x007299D0
#endif
    static ETCInterfaceType __fastcall StatGetInterfaceType() { return TCI_CREATURE_EXPRESSION; }
    void Update(CAnimateThing& animation, const CAnimateThingUpdate& update);   // 0x00729200
};
#endif
