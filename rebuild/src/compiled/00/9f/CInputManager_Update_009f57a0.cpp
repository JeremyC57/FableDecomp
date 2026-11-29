// 009f57a0 CInputManager::Update
// Inline-budget: the mouse and keyboard scan sites call the event copy routine; the joystick and character sites expand it.
#define FABLE_RETAIL_PASS31_CINPUTEVENT_COPY_BODY
#define FABLE_RETAIL_PASS31_CINPUTMANAGER_UPDATE_HELPERS
#define FABLE_RETAIL_STLP_PASS22_FLARE_ABI
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#define FABLE_RETAIL_INPUT_EVENT_UNION_PASS29
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C2DVECTOR
#include "engine/C3DVector.h"
#include "engine/C2DVector.h"
// Leaf: ?Update@CInputManager@@UAEXXZ
// Flags: /d2inlT70
#define FABLE_RETAIL_CINPUTMANAGER_UPDATE_PASS29
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CINPUTEVENT_COPY
#define FABLE_RETAIL_CINPUTEVENTPACKAGE
#define FABLE_RETAIL_CDISKFILEWIN32
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CJOYSTICK
#define FABLE_RETAIL_CJOYSTICK_VIRTUALS
#define FABLE_RETAIL_CKEYBOARD
#define FABLE_RETAIL_CMOUSE
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "boost/scoped_ptr.h"
#include "engine/CInputEventPackage.h"
#include "engine/CInputEventScanInfo.h"
#include "engine/CDiskFileWin32.h"
#include "engine/CCountedPointer.h"
#include "engine/CInkeyBuffer.h"
#include "engine/CMaintainedEvent.h"
#include "engine/CMouse.h"
#include "engine/CKeyboard.h"
#include "engine/CJoystick.h"
#include "engine/CInputManager.h"
#include "engine/GFGetTime.h"
void CInputManager::Update()
{
    CInputEventScanInfo info;
    CInputEvent event;
    ++NoUpdates;
    if (Loading) {
        LoadEventPackage();
        return;
    }
    if (PMouse.get())
        PMouse->Update();
    if (PKeyboard.get())
        PKeyboard->Update();
    long no_joysticks = PJoysticks.size();
    long c1;
    for (c1 = 0; c1 < no_joysticks; ++c1)
        PJoysticks[c1]->Update();
    EmptyEventStore();
    bool have_event;
    if (PMouse.get()) {
        for (have_event=PMouse->EventScanStart(info, event); have_event; have_event=PMouse->EventScanNext(info, event)) {
#ifdef _MSC_VER
#pragma inline_depth(1)
#endif
            AddEventToStore(event);
#ifdef _MSC_VER
#pragma inline_depth()
#endif
        }
        PMouse->EventScanEnd(info);
    }
    if (PKeyboard.get()) {
        for (have_event=PKeyboard->EventScanStart(info, event); have_event; have_event=PKeyboard->EventScanNext(info, event)) {
#ifdef _MSC_VER
#pragma inline_depth(1)
#endif
            AddEventToStore(event);
#ifdef _MSC_VER
#pragma inline_depth()
#endif
        }
        PKeyboard->EventScanEnd(info);
    }
    for (c1 = 0; c1 < no_joysticks; ++c1) {
        if (PJoysticks[c1].Get()) {
            for (have_event=PJoysticks[c1]->EventScanStart(&info, &event); have_event; have_event=PJoysticks[c1]->EventScanNext(&info, &event)) {
                AddEventToStore(event);
            }
            PJoysticks[c1]->EventScanEnd(&info);
        }
    }
    wchar_t character;
    bool pressed;
    while (GInkeyBuffer.GetChar(&character, &pressed) == true) {
        if (pressed == true)
            event.SetAsCharPressed(character, GFGetTime());
        else
            event.SetAsCharReleased(character, GFGetTime());
        AddEventToStore(event);
    }
    if (Saving)
        SaveEventPackage();
}