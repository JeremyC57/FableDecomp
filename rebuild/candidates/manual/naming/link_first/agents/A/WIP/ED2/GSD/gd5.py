"""gd5.py : GetDef kit, part 5 (view4): the home 0057ff92 as the shared template instance"""
import os,glob,subprocess
V=os.environ['L']+'/view4/draft/'; os.chdir(os.environ['W']); a='0057ff92'
t=subprocess.check_output(['git','show','HEAD:'+glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%a)[0]],text=True).split('\n'); h=''.join(l+'\n' for l in t[:next(i for i,l in enumerate(t) if not l.startswith('//'))])
open(V+a+'.cpp','w').write(h+'''// ED2 2026-12-24: on the shared headers; the template body is engine/CDefClassBase_GetSubDef.h, so this copy is a pick-any COMDAT as every
//   other instance of it (it was a strong explicit specialization on local stand-ins). The unnamed-namespace helper only names it.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CAPPEARANCEMODIFIERDEF_SIZE_BODY
#define FABLE_RETAIL_CAPPEARANCEMODIFIERDEF_STATGETTYPENAME
#include "fable_string.h"
#include "engine/CDefClassBase.h"
#include "engine/CAppearanceModifierDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CDefClassBase_GetSubDef.h"
namespace {
bool (CDefClassBase::* ReferenceGetSubDefCAppearanceModifierDef())(CDefPointer<const CAppearanceModifierDef>*) const
{
    return &CDefClassBase::GetSubDef<CAppearanceModifierDef>;
}
}
''')
