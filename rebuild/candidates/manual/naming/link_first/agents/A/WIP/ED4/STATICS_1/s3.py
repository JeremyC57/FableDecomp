"""E4_STATICS_1, part 3: exit destructors as thin rows of their landed initializer row (the form of 0x0122A9E0)"""
import os,sys; sys.path.insert(0,os.environ['L']+'/tools'); from edlib import *
P=lambda o,n:"Ego_r.pdb %s and FableWin.pdb have `dynamic atexit destructor for '%s''"%(o,n)
D='the function is compiler-generated; the static is named in the initializer row'
A=[('01228eec','0121a8c1','TITLE_NAME',P('tc_inventory.obj','TITLE_NAME')),
('01228f4d','0121a9a9','WEAPONS_SUBTITLE',P('tc_inventory_trade.obj','WEAPONS_SUBTITLE')),
('01228f57','0121a9c6','CLOTHES_SUBTITLE',P('tc_inventory_trade.obj','CLOTHES_SUBTITLE')),
('01228f61','0121a9e3','ITEMS_SUBTITLE',P('tc_inventory_trade.obj','ITEMS_SUBTITLE')),
('01229250','0121dfe0','UNKNOWN_THREAT_OPINION_SOURCE',P('tc_opinion_of_hero.obj','UNKNOWN_THREAT_OPINION_SOURCE')),
('0122a680','01223ff0','GSystemManager',P('lib_system_manager.obj','GSystemManager')),
('0122add0','01224b00','g_soundLock',D),('0122ade0','01224b20','g_lock_0143bb14',D),('0122adf0','01224b40','g_DefaultAllocator',D),('0122ae30','01224bc0','g_OpenAL',D+' (GameCODA SDK 2.10, SalOpenAL.obj)')]
for a,i,s,b in A:
    fresh(a); p=path(a); t,nl=rd(p); old=[x for x in t.split('\n') if x.startswith('// Leaf:')][0][9:].strip(); q=path(i).split('src/compiled/')[1]
    wr(p,"// `dynamic atexit destructor for '%s'' -- destroys the static %s at exit\n// Leaf: _$E2\n// Retail: Fable.exe @ 0x%s, 10 bytes: the `_$E2` that the initializer row 0x%s registers with _atexit.\n// Name: %s.\n// Initializer / atexit pair unit (the form of 0x0122A9E0, kit P4B_EP9): VC7.1 emits a static's atexit destructor only in the TU that defines the static, so this row is an\n//   Option S thin row of the initializer's unit: it includes that file and has no code of its own. Was a stand-in (%s).\n#include \"../src/compiled/%s\"\n"%(s,s,a.upper(),i.upper(),b,old,q),nl)
