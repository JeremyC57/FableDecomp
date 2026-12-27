#ifndef FABLE_ENGINE_CCREATUREACTION_DECLAREPLAYERACRIMINAL_H
#define FABLE_ENGINE_CCREATUREACTION_DECLAREPLAYERACRIMINAL_H
// Complete original owner from both original PDBs.
#include "engine/CCreatureActionBase.h"
class CThingPlayerCreature;
class CCreatureAction_DeclarePlayerACriminal:public CCreatureActionBase{
public:
 CCreatureAction_DeclarePlayerACriminal(const CCreatureAction_DeclarePlayerACriminal & p0);
 CCreatureAction_DeclarePlayerACriminal(CThingCreatureBase & p0, CThingPlayerCreature & p1);
 virtual void PerformAction();
 virtual CCreatureActionBase * Clone() const;
private:
 CIntelligentPointer<CThingPlayerCreature> PCriminal;
public:
#ifndef FABLE_RETAIL_CCREATUREACTION_DECLAREPLAYERACRIMINAL_IMPLICIT_DTOR   // opt-in (account C, 2026-12-25), off by default: the implicit destructor, expanded in the deleting destructor 0x00910C90
 virtual ~CCreatureAction_DeclarePlayerACriminal();
#endif
 CCreatureAction_DeclarePlayerACriminal & operator=(const CCreatureAction_DeclarePlayerACriminal & p0);
};
FABLE_STATIC_ASSERT_AT(18, sizeof(CCreatureAction_DeclarePlayerACriminal)==176);
#endif
