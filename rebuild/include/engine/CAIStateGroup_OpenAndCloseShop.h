#ifndef FABLE_ENGINE_CAISTATEGROUP_OPENANDCLOSESHOP_H
#define FABLE_ENGINE_CAISTATEGROUP_OPENANDCLOSESHOP_H
#ifdef FABLE_RETAIL_OPEN_CLOSE_SHOP_PASS29
#include "engine/CAIStateGroupBase.h"
class CAIStateGroup_OpenAndCloseShop : public CAIStateGroupBase {
#ifdef FABLE_RETAIL_CAISTATEGROUP_OPENANDCLOSESHOP_R1_DECLS   // agent BEH8 (row 0x00901C13 Alloc, R1 vftable gate): the retail vftable 0x0128AC9C slots bound to CAIStateGroup_OpenAndCloseShop spellings the branch lacks; declarations only
public:
    static CAIStateGroupBase* FABLE_FASTCALL Alloc();                   // row 0x00901C13
    virtual bool InitCreaturePosition();                                // slot 3 0x00926B30 ?InitCreaturePosition@CAIStateGroup_OpenAndCloseShop@@UAE_NXZ
    virtual bool IsRunnable();                                          // slot 11 0x00926C50 ?IsRunnable@CAIStateGroup_OpenAndCloseShop@@UAE_NXZ
    virtual void InitStateGroup(class CWorld const &, class CThingAICreature &);// slot 13 0x00926A10 ?InitStateGroup@CAIStateGroup_OpenAndCloseShop@@UAEXABVCWorld@@AAVCThingAICreature@@@Z
private:
#endif
    bool GoToInsideFace;
    bool Lock;
public:
    virtual void Update();
};
FABLE_STATIC_ASSERT_AT(11, sizeof(CAIStateGroup_OpenAndCloseShop)==24);
#endif
#endif
