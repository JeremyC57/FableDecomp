#ifndef FABLE_ENGINE_CTCDRAINLIFE_H
#define FABLE_ENGINE_CTCDRAINLIFE_H
#ifdef FABLE_RETAIL_CTCDRAINLIFE_PASS22
#include "engine/CTCBase.h"
#include "engine/CDefPointer.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CSpecialAbilitiesDrainLifeDef.h"
#include "stlport/fable_containers.h"
class CThingCreatureBase;
class CTCDrainLife:public CTCBase {
public:
 CDefPointer<const CSpecialAbilitiesDrainLifeDef> PDef;
 long SpellLevel;
 CIntelligentPointer<CThing> PItemRemoved;
 std::vector<CIntelligentPointer<CThing> > Shots;
 bool JustReleased;
 long SpellDelayFrames;
#ifdef FABLE_RETAIL_VT_CTCDRAINLIFE
 // Opt-in (row 0x007C30E0): the constructor and every virtual function of the class records of Ego_r.pdb and FableWin.pdb; class table 0x0126E284. Declarations only.
 CTCDrainLife(CThing&);                                                  // 0x007C30E0
 virtual ~CTCDrainLife();                                                //  0 0x007C3E70; 0x007C31C0
 virtual void OnRemove();                                                //  2 0x007C3030
 virtual bool HasFrameUpdate() const;                                    //  8 0x007C3C10
 virtual void OnKill();                                                  // 14 0x007C3020
 virtual ETCInterfaceType GetInterfaceType() const;                      // 21 0x007C3BE0
 virtual CCharString GetClassTypeName() const;                           // 22 0x007C3BF0
#endif
 virtual void FrameUpdate();                                             //  9 0x007C36A0
#ifdef FABLE_RETAIL_CTCDRAINLIFE_CAST_SETTERS
    // Opt-in (row 0x008BA7F0): members of FableWin.pdb that retail expands there. Needs FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN and _COPY. No layout change.
public:
    void SetAICast(long level, long drain_def_index);                    // 0x007C3040
    void SetPItemRemoved(CIntelligentPointer<CThing> item) { PItemRemoved = item; }
#endif
#ifdef FABLE_RETAIL_DRAIN_PULSE_PASS29
 long GetSoulEffect() const;
#endif
private:
 void DoDrain(CThingCreatureBase*);
#ifdef FABLE_RETAIL_CTCDRAINLIFE_CANCELMOVE_DECL
    // Opt-in (row 0x007C3000): PDB name. Declaration only, no layout change.
public:
    void CancelMove();
#endif
};
FABLE_STATIC_ASSERT_AT(22, sizeof(CTCDrainLife)==0x30);
#endif
#endif
// Retail opt-in (Codex pass22): complete original component,retail vector12,original private DoDrain signature.
