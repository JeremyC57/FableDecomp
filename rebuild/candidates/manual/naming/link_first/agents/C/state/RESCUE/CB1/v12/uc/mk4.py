import re,os
exec(open(os.environ['L']+'/v12/uc/mk1.py').read().split('for a,c,fn')[0])
CM='''#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_CCOUNTEDPOINTER_VISIBLE_CALLED_CTOR
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_POINTEE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_CUIDEF
#define FABLE_RETAIL_CMANAGER
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_MAP
'''
h,b=head('00549230')
put('00549230',h,'''#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_CCOUNTEDPOINTER_VISIBLE_CALLED_CTOR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CACTIONPARAMULONG
#define FABLE_RETAIL_CACTIONPARAMULONG_INLINE_DTOR
#define FABLE_RETAIL_CACTION_ADDPARAM_INLINE
#pragma optimize("s", on)
#include "engine/NUISystem_CTextSlider.h"
#include "engine/NUISystem_CActionParamULONG.h"
#pragma optimize("", on)
#include "engine/NUISystem_CAction.h"

namespace NUISystem {
void CTextSlider::Initialise()
{
    CChangingStateComponent::Initialise();
    if (PRightArrow) {
        CCountedPointer<CComponent> child(PRightArrow);
        GetParent()->AddChild(child);
        PRightArrow->SetParent(GetParent());
        PRightArrow->Initialise();
    }
    if (PLeftArrow) {
        CCountedPointer<CComponent> child(PLeftArrow);
        GetParent()->AddChild(child);
        PLeftArrow->SetParent(GetParent());
        PLeftArrow->Initialise();
    }
    if (SelectedChild < Children.size())
        Children[SelectedChild]->ChangeState(3);
    if (!Actions.empty()) {
        CActionParam* param = new CActionParamULONG(SelectedChild);
        for (unsigned int i = 0; i < Actions.size(); ++i)
            Actions[i]->AddParam(param);
    }
    LastInputTime = Time;
}
}
// VC7.1 gives template members the state at the end of the file: the pointer's constructor and destructor are size-shaped in Fable.exe.
#pragma optimize("s", on)
''')
h,b=head('005566a0')
put('005566a0',h,CM+'''#define FABLE_RETAIL_CREDEFINERLIST_OVERRIDES
#define FABLE_RETAIL_CSCROLLABLELIST_VISIBLELIST
#define FABLE_RETAIL_CREDEFINERLIST_PREDEFINERLIST
#include "engine/CDefPointer.h"
#include "engine/NUISystem_CUIDef.h"
#include "engine/NUISystem_CRedefinerList.h"
#include "engine/NUISystem_CManager.h"

namespace NUISystem {
void CRedefinerList::Initialise()
{
    CScrollableList::Initialise();
    PRedefinerList = this;
    CDefPointer<const CUIDef> def = LoadAndReturnDef();
    if (def->UndefinedWarning) {
        PUndefinedWarning = CManager::GetInstance()->CreateComponent(def->UndefinedWarning);
        CCountedPointer<CComponent> warning(PUndefinedWarning);
        GetParent()->AddChild(warning);
        warning->SetParent(GetParent());
        warning->Initialise();
        HideComponent(PUndefinedWarning, 0.0f, 0.0f, PUndefinedWarning->GetPosition(), 0);
    }
}
}
// VC7.1 gives template members the state at the end of the file: the pointer's constructor and destructor are size-shaped in Fable.exe.
#pragma optimize("s", on)
''')
h,b=head('00558770')
put('00558770',h,CM+'''#define FABLE_RETAIL_CKEYREDEFINER_OVERRIDES
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_OUTOFLINE
#include "engine/CDefPointer.h"
#include "engine/NUISystem_CUIDef.h"
#include "engine/NUISystem_CKeyRedefiner.h"
#include "engine/NUISystem_CText.h"
#include "engine/NUISystem_CManager.h"

namespace NUISystem {
void CKeyRedefiner::Initialise()
{
    CClickable::Initialise();
    CDefPointer<const CUIDef> def = LoadAndReturnDef();
    CCountedPointer<CText> text;
    if (!PActionText && def->ActionText) {
        Children.push_back(CCountedPointer<CComponent>(CManager::GetInstance()->CreateComponent(def->ActionText)));
        CCountedPointer<CComponent>& child = Children[Children.size() - 1];
#pragma inline_depth(0)
        text.SetStaticCast(child);
#pragma inline_depth()
        CText* action = text.Get();
        action->Initialise();
        Children[Children.size() - 1]->SetParent(this);
        PActionText = action;
    }
    if (!PKeyText && def->KeyText) {
        Children.push_back(CCountedPointer<CComponent>(CManager::GetInstance()->CreateComponent(def->KeyText)));
        CCountedPointer<CComponent>& child = Children[Children.size() - 1];
#pragma inline_depth(0)
        text.SetStaticCast(child);
#pragma inline_depth()
        CText* key = text.Get();
        key->Initialise();
        Children[Children.size() - 1]->SetParent(this);
        PKeyText = key;
    }
}
}
// VC7.1 gives template members the state at the end of the file: the pointer's constructor and destructor are size-shaped in Fable.exe.
#pragma optimize("s", on)
''')
