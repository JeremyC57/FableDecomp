"""E4_CALLS_2, part 4: IsBulletTimeActive (home 0x00419680 pick-any) and its two users; 0x00726610 std::for_each"""
import os,sys,re; sys.path.insert(0,os.environ['L']+'/tools'); from edlib import *
fresh('00419680','005dc230','0073a690')
t,n=rd(path('00419680')); wr(path('00419680'),open(os.environ['KEEP']+'/CALLS_2/00419680.txt').read(),n)
s=open(os.environ['KEEP']+'/VARS_2/a.py').read(); i=s.index("B='''"); j=s.index("t,n=rd(path('0095e790'))"); exec(s[i:j])
