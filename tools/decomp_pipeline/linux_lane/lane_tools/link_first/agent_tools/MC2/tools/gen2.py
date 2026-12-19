import sys
tmpl=open('src/ce54f0.cpp').read()
addr,func,flag,off,bid,enum,text=sys.argv[1:8]
s=tmpl.replace('BoastBanditCampKillManyBandits',func).replace('BanditCampKillManyBandits',flag).replace('0x11a',off)\
 .replace('BOAST_BANDIT_CAMP_KILL_MANY_BANDITS = 27','%s = %s'%(enum,bid)).replace('BOAST_BANDIT_CAMP_KILL_MANY_BANDITS',enum)\
 .replace('TEXT_QST_BOAST_STATE_SUCCESS_KILLMANYBANDITS',text)
open('src/%s.cpp'%addr,'w').write(s)
