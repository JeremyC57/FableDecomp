#ifndef FABLE_ENGINE_CTCACTIONUSEWINDOW_H
#define FABLE_ENGINE_CTCACTIONUSEWINDOW_H
#ifdef FABLE_RETAIL_VT_CTCACTIONUSEWINDOW
#ifndef FABLE_RETAIL_VT_CTCACTIONUSEBASE
#define FABLE_RETAIL_VT_CTCACTIONUSEBASE
#endif
#endif
#include "engine/CTCActionUseBase.h"
// Both original PDBs: CTCActionUseBase inheritance, no own fields, size20.
// Donor01b994cb constructs this exact class-name literal; donor024db630 calls it.
#ifdef FABLE_RETAIL_VT_CTCACTIONUSEWINDOW
class CCharString; class CThing;
#endif
class CTCActionUseWindow:public CTCActionUseBase {
#ifdef FABLE_RETAIL_VT_CTCACTIONUSEWINDOW
// Off by default. Every virtual function of the class, in the order of the FableWin.pdb class record. Declarations only.
public:
    CTCActionUseWindow(CThing &);
public:
    virtual CCharString GetClassTypeName() const;
    virtual void OnActionUse(CThing &);
#endif
public:
 static CCharString FABLE_FASTCALL StatGetClassTypeName(){return CCharString("CTCActionUseWindow",-1);}
};
FABLE_STATIC_ASSERT_AT(9, sizeof(CTCActionUseWindow)==20);
#endif
