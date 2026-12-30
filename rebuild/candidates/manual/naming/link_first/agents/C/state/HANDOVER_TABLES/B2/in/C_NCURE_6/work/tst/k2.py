import sys;sys.argv=['x'];import os;os.environ['ECHO']='1'
import tg;tg.tabs()
s=dict(tg.SPEC['00607330']);s['cases']=[('IsBook=0;kind2=1',0)];tg.SPEC['00607330']=s
t=tg.run('00607330',tg.build('00607330'));i=t.find('Unhandled');print(t[max(0,i-700):i+200] if i>=0 else t[:300])
