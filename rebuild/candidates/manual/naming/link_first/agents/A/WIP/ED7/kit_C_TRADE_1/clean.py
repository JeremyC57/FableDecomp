"""clean.py : tries small clean-ups of the code one by one; keeps those that change no byte; writes min/clean.cpp"""
from ev import *
t=open(KD+'min/str0.cpp',encoding='latin1').read(); B0=ev(t); print('base',B0)
def tr(name,f):
    global t; u=f(t)
    if u==t: print(name,'nothing to do'); return
    r=ev(u); print(name,'OK' if not r else r[:5],flush=True)
    if not r: t=u
i=t.index('#ifdef GAME_COMP_DEBUG'); j=t.index('#endif\n',t.index('#define TRADE_SUCCESS(condition, line) ((void)(condition))'))+7
def nomac(s):
    a=s.index('#ifdef GAME_COMP_DEBUG'); b=s.index('#endif\n',s.index('#define TRADE_SUCCESS(condition, line) ((void)(condition))'))+7; s=s[:a]+s[b:]
    return re.sub(r'TRADE_SUCCESS\((.*), \d+\);',r'\1;',s)
tr('no TRADE_SUCCESS',nomac)
tr('no dead assert arms',lambda s: re.sub(r'if \(!(.*)\) \{ FABLE_RETAIL_ASSERT_ARM\(false\); \}',r'\1;',s))
def fors(s):
    a=s.index('// 005a30a1'); b=s.index('// 0059c6dd'); x=s[a:b]; x=x.replace('if (false) {} else for','for'); k=x.index('for (std::map<long,long>::const_iterator i'); x=x[:k]+re.sub(r'\bi\b','it',x[k:]); return s[:a]+x+s[b:]
tr('plain for in 005a30a1',fors)
tr('plain for in 005aceda',lambda s: s.replace('if (false) {} else for','for'))
tr('enumerator',lambda s: s.replace('(NInventory::EInventoryCategoryIdentifier)0xc','NInventory::INVENTORY_CATEGORY_IDENTIFIER_TRADE_SELL'))
tr('comments',lambda s: s.replace("the pplayer's ptc_inventory","the hero's inventory").replace('the pplayer','the hero'))
tr('end pragma',lambda s: s.replace('#pragma optimize("sy",on)\n',''))
tr('no second count',lambda s: s.replace('''#ifdef _MSC_VER
#pragma optimize("t",on)
#pragma optimize("y",on)
#endif''','''#pragma optimize("ty",on)'''))
tr('wanted refs',lambda s: re.sub(r'\bclothes_wanted\b','TotNumClothesWanted',re.sub(r'\bitems_wanted\b','TotNumItemsWanted',re.sub(r'    // Keep the wanted.*\n    long& clothes.*\n    long& items.*\n','',s))))
open(KD+'min/clean.cpp','w',encoding='latin1').write(t)
