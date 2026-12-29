// NTCScriptedControl::CActionTalkBase::InitialiseDefaultCameraTags() -- fill the static default conversation camera-tag list
// Leaf: ?InitialiseDefaultCameraTags@CActionTalkBase@NTCScriptedControl@@CIXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x007167E0, 842 bytes, `?InitialiseDefaultCameraTags@CActionTalkBase@NTCScriptedControl@@CIXXZ`
//   (private static __fastcall, no arguments, plain `ret`).
// Label correction: catalog "CActionTalkBase_InitMorphs_Hardcoded" -> NTCScriptedControl::CActionTalkBase::InitialiseDefaultCameraTags
//   (Ego_r.pdb name at the donor address; static DefaultCameraTags @ 0x013BAD18 per the landed 0x007196D0 notes).
// Callees: vector<CSubtitledMessage::CCameraTag>::_M_insert_overflow 0x007196D0 (thiscall, the push_back overflow).
// Shape: seven inlined STLport push_back calls of a 24-byte camera tag built in one stack temporary: the six enum
//   values are loaded into registers, stored to the temporary and (when there is room) stored again through the
//   finish pointer (placement-new null check, then `_M_finish += 24` re-read from memory); otherwise
//   _M_insert_overflow(finish, tag, __false_type(), 1, true). The register-held fields need the growth path's body in
//   the TU (same-TU noinline _M_insert_overflow + its two algorithm callees, as retail compiled them here): with only a
//   declaration the temporary escapes and the finish copy is re-read from the frame (890v842; a const-reference or a
//   user copy constructor does not help). FABLE_STLP_OUTOFLINE_UNINIT_COPY / _FILL_N give that body.
// Enumerators: NConversationTypes in the shared header; values: installed-game misc_def_types.h (header_enums.csv).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CTCSCRIPTEDCONTROL_ACTIONBASE
#define FABLE_RETAIL_CSUBTITLEDMESSAGE_PASS29
#define FABLE_RETAIL_CACTIONTALKBASE_DEFAULTCAMERATAGS
#define FABLE_RETAIL_VT_CTCSCRIPTEDCONTROL_ACTIONBASE
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThing.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/NTCScriptedControl_CActionTalkBase.h"

using namespace NConversationTypes;

void FABLE_FASTCALL NTCScriptedControl::CActionTalkBase::InitialiseDefaultCameraTags()
{
    {
        CSubtitledMessage::CCameraTag tag = { SPEAKEE, BEHIND_LEFT_SHOULDER_NEAR, SPEAKER, FOCUS_FACE, NO_ZOOM, VIEW_MEDIUM };
        DefaultCameraTags.push_back(tag);
    }
    {
        CSubtitledMessage::CCameraTag tag = { SPEAKEE, BEHIND_LEFT_SHOULDER_NEAR, SPEAKER, FOCUS_FACE, NO_ZOOM, VIEW_MEDIUM };
        DefaultCameraTags.push_back(tag);
    }
    {
        CSubtitledMessage::CCameraTag tag = { SPEAKER, IN_FRONT_OF_FACE, SPEAKER, FOCUS_FACE, NO_ZOOM, VIEW_MEDIUM };
        DefaultCameraTags.push_back(tag);
    }
    {
        CSubtitledMessage::CCameraTag tag = { SPEAKER, BEHIND_LEFT_SHOULDER_NEAR, SPEAKEE, FOCUS_FACE, NO_ZOOM, VIEW_MEDIUM };
        DefaultCameraTags.push_back(tag);
    }
    {
        CSubtitledMessage::CCameraTag tag = { SPEAKER, BEHIND_RIGHT_SHOULDER_NEAR, SPEAKEE, FOCUS_FACE, NO_ZOOM, VIEW_MEDIUM };
        DefaultCameraTags.push_back(tag);
    }
    {
        CSubtitledMessage::CCameraTag tag = { SPEAKER, IN_FRONT_OF_FACE, SPEAKER, FOCUS_FACE, NO_ZOOM, VIEW_MEDIUM };
        DefaultCameraTags.push_back(tag);
    }
    {
        CSubtitledMessage::CCameraTag tag = { NONE, POS_LEFT, NONE, FOCUS_LEVEL, NO_ZOOM, VIEW_MEDIUM };
        DefaultCameraTags.push_back(tag);
    }
}
