#ifndef FABLE_ENGINE_CTCACTIONUSEACTIVATEQUEST_H
#define FABLE_ENGINE_CTCACTIONUSEACTIVATEQUEST_H
#ifdef FABLE_RETAIL_VT_CTCACTIONUSEACTIVATEQUEST
#ifndef FABLE_RETAIL_VT_CTCACTIONUSEBASE
#define FABLE_RETAIL_VT_CTCACTIONUSEBASE
#endif
#endif
// New header (chunk 2039, row 0x006ACA30 CThingPlayerCreature::OnCollisionWithObject): the quest-activating action-use component,
// derived from CTCActionUseBase (interface TCI_ON_ACTION_USE, inherited StatGetInterfaceType). Ego_r.pdb / FableWin.pdb
// ?StatGetClassTypeName@CTCActionUseActivateQuest@@SI?AVCCharString@@XZ: out of line in the TC registry TU (retail 0x004D57FA:
// `push -1 ; push "CTCActionUseActivateQuest" ; ... call CCharString::CCharString(const char*, long)` into the hidden result) and
// expanded in CThing::HasTC<CTCActionUseActivateQuest> (retail's unreferenced COMDAT copy 0x006AE680 and the row 0x006ACA30 build
// the literal string in place), so the body is in the class. Needs FABLE_RETAIL_CTCBASE, FABLE_RETAIL_CCHARSTRING.
#include "fable_string.h"
#include "engine/CTCActionUseBase.h"
#ifdef FABLE_RETAIL_VT_CTCACTIONUSEACTIVATEQUEST
class CCharString; class CThing;
#endif
class CTCActionUseActivateQuest : public CTCActionUseBase {
#ifdef FABLE_RETAIL_VT_CTCACTIONUSEACTIVATEQUEST
// Off by default. Every virtual function of the class, in the order of the FableWin.pdb class record. Declarations only.
public:
    CTCActionUseActivateQuest(CThing &);
public:
    virtual CCharString GetClassTypeName() const;
    virtual void OnActionUse(CThing &);
#endif
#ifdef FABLE_RETAIL_CTCACTIONUSEACTIVATEQUEST_ONACTIONUSE
public:   // Add-only opt-in (row 0x007EF600): Ego_r.pdb / FableWin.pdb ?OnActionUse@CTCActionUseActivateQuest@@UAEXAAVCThing@@@Z, the CTCActionUseBase slot-28 override
#ifndef FABLE_RETAIL_VT_CTCACTIONUSEACTIVATEQUEST
    virtual void OnActionUse(CThing& user);
#endif
#endif
public:
    static CCharString __fastcall StatGetClassTypeName() { return CCharString("CTCActionUseActivateQuest"); }
};
#endif
