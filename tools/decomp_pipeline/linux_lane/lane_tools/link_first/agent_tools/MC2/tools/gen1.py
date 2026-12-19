import sys
tmpl=open('src/ce4770.cpp').read()
addr,func,flag,off,bid,enum,text=sys.argv[1:8]
s=tmpl.replace('BoastDarkwoodSaveAllTraders',func).replace('DarkwoodAllTradersAlive',flag).replace('0x10b',off)\
 .replace('BOAST_DARKWOOD_SAVE_ALL_TRADERS = 9','%s = %s'%(enum,bid)).replace('BOAST_DARKWOOD_SAVE_ALL_TRADERS',enum)\
 .replace('TEXT_QST_BOAST_STATE_FAILED_ALLTRADERSALIVE',text)
open('src/%s.cpp'%addr,'w').write(s)
