"""gd10.py : GetDef kit, part 10 (view4): 00646dbd (on kit 2's text, or HEAD's when kit 2 has landed) shares GetDef<CThingObjectDef>; Leaf line of 00708600"""
import os
exec(open(os.environ['KEEP']+'/GSD/gd8.py').read().split('# 0071da70')[0])
s=head('00646dbd')
if os.environ.get('K2'): s=open(L+'/view/draft/00646dbd.cpp').read()
i=s.index('template <> __declspec(noinline) bool CDefinitionManager::GetDef<CThingObjectDef>'); j=s.index('class CGraphicDataBank;',i); s=s[:i]+s[j:]
s=s.replace('#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD\n',G.replace('CTHINGBASEDEF','CTHINGOBJECTDEF').replace('0x0042AF3C','0x0042B040'),1); w('00646dbd',s)
s=open(V+'00708600.cpp').read(); s=s.replace('// Leaf: erase\n','// Leaf: ?erase@?$vector@VCModifierEntry@CTCHeroAttachableAppearanceModifiers@@V?$allocator@VCModifierEntry@CTCHeroAttachableAppearanceModifiers@@@std@@@std@@QAEPAVCModifierEntry@CTCHeroAttachableAppearanceModifiers@@PAV34@@Z\n'); w('00708600',s)

# 00706b50, 00579786: no copy of _M_insert_dispatch in the object, the call goes to the landed home 0x005794C3
M='#define FABLE_RETAIL_STLP_LIST_INSERT_DISPATCH_DECL_PASS33   // list<long>::_M_insert_dispatch is called at its home 0x005794C3\n'
s=open(V+'00706b50.cpp').read(); k='#define FABLE_RETAIL_STLP_LIST\n'; assert s.count(k)==1; s=s.replace(k,M+k,1); w('00706b50',s)
s=open(V+'00579786.cpp').read(); k='#define FABLE_RETAIL_STLP_LIST_INSERT_DISPATCH_NOINLINE\n'; assert s.count(k)==1; w('00579786',s.replace(k,M,1))
