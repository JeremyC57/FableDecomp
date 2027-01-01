import sys,os; K=os.environ['L']+'/kit_C_TRADE_1/'; sys.path.insert(0,K)
from ev import ev
print(ev(open(K+'st/rebuild/src/compiled/00/5a/CTCInventoryTrade_ConstructNormalShopList_005a04f7.cpp',encoding='latin1').read(),'unit'))
