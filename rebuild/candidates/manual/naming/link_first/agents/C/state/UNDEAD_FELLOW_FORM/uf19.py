import sys,os,re,subprocess
sys.path.insert(0,os.environ['S']+'/tmp1/mv')
from uf18 import *
if __name__=='__main__':
    J=[]
    for nm,sw in (('p',A+D+PD),('X',A+D+PD+X)):
        t=ret(HEAD%(sw,SP(0)))
        for T in (40,48,52,56,60,63,66,70): J.append(('u19_%sT%d'%(nm,T),t,F0+['/d2inlT%d'%T],[]))
    rep(J)
