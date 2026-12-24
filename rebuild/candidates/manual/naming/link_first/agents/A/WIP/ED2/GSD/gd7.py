"""gd7.py : GetDef kit, part 7 (view4): the other strong definers of GetSubDef<CAppearanceModifierDef>: 00869020 00868e50 005b4a95 005b4eba"""
import os,re,glob,subprocess
W=os.environ['W']; L=os.environ['L']; V=L+'/view4/draft/'; os.chdir(W)
def head(a): return subprocess.check_output(['git','show','HEAD:'+glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%a)[0]],text=True)
def cutdef(s,T='CAppearanceModifierDef'):
    m=re.search(r'template<> bool CDefClassBase::GetSubDef<%s>\(.*?\n\}\n'%T,s,re.S); return s[:m.start()]+s[m.end():]
M='''#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CAPPEARANCEMODIFIERDEF_SIZE_BODY   // the pick-any copy = the home 0x0057FF92
#define FABLE_RETAIL_CAPPEARANCEMODIFIERDEF_STATGETTYPENAME
'''
SZ='''// The shared size bodies end with optimize("", on): the row's size setting again.
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
'''
RR='#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD\n'
G='#include "engine/CTCHeroAttachableAppearanceModifiers.h"\n'
for a in '00869020 00868e50 005b4a95 005b4eba'.split():
    s=open(L+'/view/draft/005b4eba.cpp').read() if a=='005b4eba' and os.environ.get('K2') else head(a)
    s=cutdef(s); m=M+('' if 'SETDYNAMICCAST_REREAD' in s else RR); m=''.join(l+'\n' for l in m.rstrip('\n').split('\n') if not re.search(r'^#define %s\b'%l.split()[1],s,re.M))
    if '#define FABLE_RETAIL_CCLASS\n' not in s: m+='#define FABLE_RETAIL_CCLASS\n#define FABLE_RETAIL_BASE_OBJECT\n#define FABLE_RETAIL_CDEFSTRINGTABLE\n'
    if a=='005b4a95': m+='''#define FABLE_RETAIL_CVECTORMAP_LOWERBOUND_SPEED_OWNER
#define FABLE_RETAIL_CVECTORMAP_CONST_LOWERBOUND_SPEED_OWNER_PASS27
#define FABLE_RETAIL_TRADE_COMPONENT_QUERY_PASS33
#define FABLE_RETAIL_CTHING_COMPONENT_QUERY_PASS27
'''
    if a.startswith('00868') or a.startswith('00869'): m+='#define FABLE_RETAIL_STLP_LONG_LIST_SIZE_OWNERS\n'
    if a=='00869020': m+='#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27\n'
    if 'CDefClassBase_GetSubDef.h' not in s:
        if a.startswith('005b'): k='#include "engine/CTCShop.h"\n'; s=s.replace(k,k+'#include "engine/CDefClassBase_GetSubDef.h"\n'+SZ,1)
        else: 
            inc=[x for x in re.finditer(r'^#include .*\n',s,re.M)][-1]; s=s[:inc.end()]+'#include "engine/CDefClassBase_GetSubDef.h"\n'+s[inc.end():]
    s=s.replace('#define FABLE_RETAIL_DEF_CLASS_BASE\n','#define FABLE_RETAIL_DEF_CLASS_BASE\n'+m,1)
    if 'LONG_LIST_SIZE' in s: s=s.replace('#include "stlport/fable_map.h"\n','#include "fable_compiler.h"\n#include "stlport/fable_action_params_list.h"\n#include "stlport/fable_map.h"\n',1)
    open(V+a+'.cpp','w').write(s)
# 005b5be6: the def classes from the shared headers, the inventory class stays local
s=head('005b5be6'); i=s.index('void ReleaseDef_s7(void* def);'); j=s.index('struct CSuitPartMap {')
STRONG='''// GetDef<CThingBaseDef> 0x0042AF3C and GetSubDef<CHeroSuitDef> 0x005935C4: the shared templates' text as strong definitions, as this row had
// them; other landed rows still define the two symbols strongly. Size mode with a frame pointer, as the homes.
#ifdef _MSC_VER
#pragma optimize("y", off)
#pragma optimize("s", on)
#endif
template<> __declspec(noinline) bool CDefinitionManager::GetDef<CThingBaseDef>(long index, CDefPointer<const CThingBaseDef>* out) const
{
    if (index > 0) {
        CDefPointer<const CDefClassBase> def = GetPDefFromGlobalIndex(index);
        if (def.Get()) {
            out->SetDynamicCast(def);
            return true;
        }
    }
    return false;
}
template<> __declspec(noinline) bool CDefClassBase::GetSubDef<CHeroSuitDef>(CDefPointer<const CHeroSuitDef>* out) const
{
    const CSubDefInfo* info = GetPSubDefInfo(CHeroSuitDef::StatGetTypeName());
    if (info) {
        CDefPointer<const CDefClassBase> def(PDefManager->GetPDefFromGlobalIndex(info->DefIndex));
        out->SetDynamicCast(def);
        return true;
    }
    return false;
}
#ifdef _MSC_VER
#pragma optimize("", on)
#pragma optimize("s", on)
#endif
'''
s=s[:i]+'''#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
'''+M+'''#define FABLE_RETAIL_CHEROSUITDEF_STATGETTYPENAME
#include "fable_string.h"
#include "engine/CDefClassBase.h"
#include "engine/CDefPointer.h"
#include "engine/CThingBaseDef.h"
#include "engine/CHeroSuitDef.h"
#include "engine/CAppearanceModifierDef.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CDefClassBase_GetSubDef.h"
'''+STRONG+'class CThing;\n'+s[j:]
s=s.replace('class CGameDefinitionManager : public CDefinitionManager { public: };   // RTTI CGameDefinitionManager : CDefinitionManager\n','')
i=s.index('        CDefPointer<const CThingBaseDef> def;'); j=s.index('    } else {\n        SetUpSelectedClothes();\n        if (UseM')
s=s[:i]+'''        CDefPointer<const CThingBaseDef> def;
        GetDefinitionManager().GetDef(itemDefIndex, &def);
        CDefPointer<const CHeroSuitDef> suit;
        if (def->GetSubDef(&suit)) {
            if (UseMannequin)
                SetThingAsWearingClothingSuit(*PMannequin, itemDefIndex);
        } else {
            SetUpSelectedClothes();
            CDefPointer<const CAppearanceModifierDef> modifier;
            def->GetSubDef(&modifier);
            if (modifier->SuitPart != 0)
                CurrentClothingSelected[modifier->SuitPart] = itemDefIndex;
            if (UseMannequin)
                SetThingAsWearingSelectedClothes(*PMannequin);
        }
'''+s[j:]
i=s.index('struct CSuitPartMap {'); j=s.index('};\n',i)+3; s=s[:i]+'typedef std::map<EClothingSuitPart, long> CSuitPartMap;   // operator[] 0x005BBBF3, called out of line\n'+s[j:]
s=s.replace('#define FABLE_RETAIL_CHEROSUITDEF_STAT','#define FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY\n#define FABLE_RETAIL_CHEROSUITDEF_STAT',1)
open(V+'005b5be6.cpp','w').write(s)
# 005850fd: its strong text already has the home's bytes; now pick-any as every other instance
s=head('005850fd'); k='template <>\nbool CDefClassBase::GetSubDef('; assert k in s
s=s.replace(k,'template <>\ninline __declspec(noinline) bool CDefClassBase::GetSubDef(',1); open(V+'005850fd.cpp','w').write(s)
# 005b43a2 (C's row; draft of the def part only)
s=head('005b43a2'); i=s.index('struct SNode {'); j=s.index('#define FABLE_RETAIL_CDELETION\n')
HD=s[:i].replace('#pragma optimize("s", on)\n','',1); k='#define FABLE_RETAIL_STLP_LIST\n'
HD=HD.replace(k,'''#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
'''+M+'#define FABLE_RETAIL_CHEROSUITDEF_STATGETTYPENAME\n#define FABLE_RETAIL_CVECTORMAP_LOWERBOUND_SPEED_OWNER\n'+k,1)
k='template<> std::list<long>::iterator std::list<long>::erase('; assert k in HD
HD=HD.replace(k,'''#include "engine/CDefClassBase.h"
#include "engine/CDefPointer.h"
#include "engine/CThingBaseDef.h"
#include "engine/CHeroSuitDef.h"
#include "engine/CAppearanceModifierDef.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CDefClassBase_GetSubDef.h"
'''+STRONG+k,1)
s=HD+s[j:]
s=s.replace('enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)\n','')
k='typedef CVectorMap<ETC'; s=s.replace(k,'#pragma optimize("s", on)\n'+k,1)
s=s.replace('for (SNode* part = suitDef->Parts.begin(); part != suitDef->Parts.end(); part = Successor(part))','for (std::map<EClothingSuitPart, long>::const_iterator part = suitDef->SuitParts.begin(); part != suitDef->SuitParts.end(); ++part)').replace('clothing.Object &&','clothing.Get() &&')
s=s.replace('push_back_005bba94(const long& value)','push_back_005bba94(const EClothingSuitPart& value)').replace('long* last, const long& value);','long* last, const EClothingSuitPart& value);'); open(V+'005b43a2.cpp','w').write(s)
# 005b43a2, second part (row given to ED2 as a whole): vector<EClothingSuitPart> of the shared header, std::find 0x005BA7F9 (B's finding of B_FILLN_1)
s=open(V+'005b43a2.cpp').read(); i=s.index('struct CLongVector {'); j=s.index('#define FABLE_RETAIL_CDELETION\n')
s=s[:i]+'''template<> void std::vector<EClothingSuitPart>::push_back(const EClothingSuitPart& value);   // 0x005BBA94
namespace std { template <class _InputIter, class _Tp> _InputIter __fastcall find(_InputIter first, _InputIter last, const _Tp& value); }   // <EClothingSuitPart*> 0x005BA7F9
'''+s[j:]
s=s.replace('CLongVector keptParts;','std::vector<EClothingSuitPart> keptParts;').replace('push_back_005bba94(wornMod','push_back(wornMod').replace('FindLong(keptParts._M_start, keptParts._M_finish, part->first) == keptParts._M_finish','std::find(keptParts.begin(), keptParts.end(), part->first) == keptParts.end()').replace('''                    if (std::find(keptParts.begin(), keptParts.end(), part->first) == keptParts.end())
''','''                    std::vector<EClothingSuitPart>::iterator kept = std::find(keptParts.begin(), keptParts.end(), part->first);
                    if (kept == keptParts.end())
''')
open(V+'005b43a2.cpp','w').write(s)
s=open(os.environ['KEEP']+'/GSD/005ba7f9.cpp').read(); open(V+'005ba7f9.cpp','w').write(s)      # B's text (B_FILLN_1)
