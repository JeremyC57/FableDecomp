"""gd10.py : GetDef kit, part 10 (view4): 00646dbd (on kit 2's text, or HEAD's when kit 2 has landed) shares GetDef<CThingObjectDef>; Leaf line of 00708600"""
import os
exec(open(os.environ['KEEP']+'/GSD/gd8.py').read().split('# 0071da70')[0])
s=head('00646dbd')
if 'GetDef<CThingObjectDef>(long index' not in s or 'SETDYNAMICCAST_REREAD' not in s: s=open(L+'/view/draft/00646dbd.cpp').read()
i=s.index('template <> __declspec(noinline) bool CDefinitionManager::GetDef<CThingObjectDef>'); j=s.index('class CGraphicDataBank;',i); s=s[:i]+s[j:]
s=s.replace('#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD\n',G.replace('CTHINGBASEDEF','CTHINGOBJECTDEF').replace('0x0042AF3C','0x0042B040'),1); w('00646dbd',s)
s=open(V+'00708600.cpp').read(); s=s.replace('// Leaf: erase\n','// Leaf: ?erase@?$vector@VCModifierEntry@CTCHeroAttachableAppearanceModifiers@@V?$allocator@VCModifierEntry@CTCHeroAttachableAppearanceModifiers@@@std@@@std@@QAEPAVCModifierEntry@CTCHeroAttachableAppearanceModifiers@@PAV34@@Z\n'); w('00708600',s)
