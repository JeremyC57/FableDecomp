"""gd11.py : five rows defined template instances strongly at HEAD (stand-in bodies). Other landed rows still define them strongly, so a pick-any copy would clash (step 6b).
They keep the strong definition, now with the shared template's text and the state of the home. (A bare declaration of the instance beside the visible template stops VC7.1 with C1001.)"""
import os,re
V=os.environ['L']+'/view4/draft/'
BD='''template <> __declspec(noinline) bool CDefinitionManager::GetDef<CThingBaseDef>(long index, CDefPointer<const CThingBaseDef>* out) const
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
'''
SD='''template <> __declspec(noinline) bool CDefClassBase::GetSubDef<%s>(CDefPointer<const %s>* out) const
{
    const CSubDefInfo* info = GetPSubDefInfo(%s::StatGetTypeName());
    if (info) {
        CDefPointer<const CDefClassBase> def(PDefManager->GetPDefFromGlobalIndex(info->DefIndex));
        out->SetDynamicCast(def);
        return true;
    }
    return false;
}
'''
ON='#ifdef _MSC_VER\n#pragma optimize("y", off)\n#pragma optimize("s", on)\n#endif\n'; OFF='#ifdef _MSC_VER\n#pragma optimize("", on)\n#endif\n'
CR='CCreatureDef'; VP='CVillagePeopleDef'
for a,k in {'00659164':'bv','0071da70':'b','00811470':'bc','008115a0':'bc','008ed1f0':'b'}.items():
    s=open(V+a+'.cpp').read(); e=0
    s,n=re.subn(r'(?m)^#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_CTHINGBASEDEF_SIZE_BODY\b.*\n','',s); assert n==1,a
    if 'c' in k: s,n=re.subn(r'(?m)^#define FABLE_RETAIL_CDEFCLASSBASE_CREATURE_OWNER_SIZE_PASS26\b.*\n','#include "engine/CCreatureDef.h"\n' if 0 else '',s); assert n==1,a
    for m in re.finditer(r'(?m)^[ \t]*#[ \t]*include\b.*\n',s): e=m.end()
    t='// GetDef<CThingBaseDef> 0x0042AF3C%s: the shared template\'s text as %s, as this row had.\n'%({'b':'','bv':' and GetSubDef<CVillagePeopleDef> 0x00512FE0','bc':' and GetSubDef<CCreatureDef> 0x00485815'}[k],'a strong definition' if k=='b' else 'strong definitions')
    t+=ON+BD+(SD%((CR,)*3) if 'c' in k else '')+OFF+(SD%((VP,)*3) if 'v' in k else '')
    open(V+a+'.cpp','w').write(s[:e]+t+s[e:])
s=open(V+'00659164.cpp').read(); k='end of the file: speed, as GetSubDef<CVillagePeopleDef> at its home 0x00512FE0.'; assert k in s
open(V+'00659164.cpp','w').write(s.replace(k,'end of the file: speed, as at their homes.'))
# 005b43a2: list<long>'s base constructor (home 0x0042AB58) becomes a pick-any copy; strong it clashes with the copies of the other rows in the owner link (step 7b)
s=open(V+'005b43a2.cpp').read(); k='template<> std::_List_base<long, std::allocator<long> >::_List_base('; assert s.count(k)==1
open(V+'005b43a2.cpp','w').write(s.replace(k,'template<> __declspec(noinline) inline std::_List_base<long, std::allocator<long> >::_List_base('))
