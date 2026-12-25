//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   NPlayerGui::CDrawQuestInfo::AddTick(EGameAction action, bool ticked, float scale) -- look up the input assigned to the game action (primary, else secondary binding) and its display name, create a tick element for it, append it through AddElement and return its new ID (-1 when unbound or unnamed)
//   Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the local CCountedPointer members m_pObject->Data, m_pBlock->Info are the header CCountedPointer's (same offsets). Spellings unified: 00654c4a: ??$?0UCQuestInfoElementTick@NPlayerGui@@@?$CCountedPointer@UCQuestInfoElement@NPlayerGui@@@NPlayerGui@@QAE@ABU?$CCountedPointer@UCQuestInfoElementTick@NPlayerGui@@@1@@Z -> ??$?0UCQuestInfoElementTick@NPlayerGui@@@?$CCountedPointer@UCQuestInfoElement@NPlayerGui@@@NPlayerGui@@QAE@ABV?$CCountedPointer@UCQuestInfoElementTick@NPlayerGui@@@1@@Z; 0064a3ed: ?AddElement@CDrawQuestInfo@NPlayerGui@@QAEXU?$CCountedPointer@UCQuestInfoElement@NPlayerGui@@@2@@Z -> ?AddElement@CDrawQuestInfo@NPlayerGui@@QAEXV?$CCountedPointer@UCQuestInfoElement@NPlayerGui@@@2@@Z
//   Retail: Fable.exe (TLC, VC7.1) function @ 0x0064FB47, length 218 bytes (+ padding), `ret 0Ch`.
//   Callees: CTBaseSingleton<CUserProfileManager>::Get @ 0x0040D2A0, CUserProfileManager::GetAssignedInputForAction(
//   EGameAction, bool, CActionInputControl*) @ 0x00408C90, CWideString::CWideString() @ 0x0099AED0 / ~CWideString
//   @ 0x0099B510, GetActionName(const CActionInputControl&, CWideString&, bool) @ 0x00446720 (`__fastcall`),
//   operator new @ 0x00BFEA1A (0x28 bytes), CQuestInfoElementTick::CQuestInfoElementTick(const CWideString&, bool, float)
//   @ 0x00656C77, CCountedPointer<CQuestInfoElementTick>::CCountedPointer(T*) @ 0x00657176, the converting copy
//   CCountedPointer<CQuestInfoElement>(const CCountedPointer<CQuestInfoElementTick>&) @ 0x00654C4A,
//   CDrawQuestInfo::AddElement @ 0x0064A3ED, ~CCountedPointer<CQuestInfoElementTick> @ 0x00654C1E.
//   Layout: CActionInputControl (PDB, 0x1c bytes): GameAction, ControllerType, KeyboardKey, XboxButton, MouseButton, then a
//   C2DVector ControlDirection, all zeroed by its inline constructor (the floats with fldz: a size TU).
//   Shape: a frame-pointer size TU as the landed AddTimer/AddBar; the two binding lookups form one `||` condition; the
//   action name is a named local placed by VC in the dead `action` argument slot; the element ID is read through the
//   counted local before its destructor; both failure paths share `or eax,-1`.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/0064fb47 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?AddTick@CDrawQuestInfo@NPlayerGui@@QAEJW4EGameAction@@_NM@Z
// Flags: /O2 /Oy /W3
#pragma optimize("y", off)
#pragma optimize("s", on)
#define FABLE_RETAIL_QUEST_INFO_ADD_PASS33
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDRAWQUESTINFO_CTOR_PASS23
#define FABLE_RETAIL_CDRAWQUESTINFO_ADDELEMENT
#define FABLE_RETAIL_CDRAWQUESTINFO_ORACLESYMBOLPUSHBACK
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY
#define FABLE_RETAIL_CCOUNTEDPOINTER_CALLED_CTOR
#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY
#include "engine/EGameAction.h"
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_HANDLES
#define FABLE_RETAIL_CDRAWQUESTINFO_ELEMENTS
#define FABLE_RETAIL_CDRAWQUESTINFO_COUNTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#include "engine/NPlayerGui_CDrawQuestInfo.h"
#define FABLE_RETAIL_CUSERPROFILEMANAGER_HUDTOOLTIP
#define FABLE_RETAIL_CUSERPROFILEMANAGER_GETASSIGNEDINPUT_REF
#define FABLE_RETAIL_CGAMEPLAYERINTERFACE_GETACTIONNAME
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CACTIONINPUTCONTROL_DEFAULT_CTOR
#include "engine/CActionInputControl.h"
#include "engine/CUserProfileManager.h"
#include "engine/CGamePlayerInterface.h"

long NPlayerGui::CDrawQuestInfo::AddTick(EGameAction action, bool ticked, float scale)
{
    CActionInputControl input;
    if (CUserProfileManager::Get().GetAssignedInputForAction(action, true, input)
        || CUserProfileManager::Get().GetAssignedInputForAction(action, false, input)) {
        CWideString text;
        if (CGamePlayerInterface::GetActionName(input, text, true)) {
            CCountedPointer<CQuestInfoElementTick> tick(new CQuestInfoElementTick(text, ticked, scale));
            AddElement(tick);
            return tick->ID;
        }
    }
    return -1;
}
