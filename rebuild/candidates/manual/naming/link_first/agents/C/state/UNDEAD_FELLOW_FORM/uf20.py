import sys,os,re,subprocess
sys.path.insert(0,os.environ['S']+'/tmp1/mv')
from uf18 import *
if __name__=='__main__':
    INC=[os.environ['S']+'/tmp1/uf/inc']
    J=[('u20_cci',ret(HEAD%(A0+D+PD+CC+I,SP(0))),F0,INC),('u20_A',ret(HEAD%(A+D+PD+I,SP(0))),F0,INC)]
    rep(J)
