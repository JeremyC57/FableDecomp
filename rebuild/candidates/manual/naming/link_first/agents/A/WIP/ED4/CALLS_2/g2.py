"""E4_CALLS_2, part 2: CEngineInternalPrimitiveBase::CurrentInterpolationInfo 0x0143B8E0"""
import os,sys,re; sys.path.insert(0,os.environ['L']+'/tools'); from edlib import *
from g1 import sub
R='00b9e950 00bb0970 00bcf040 00bd2d90 00bd1f70 00bd5c90 00bd71b0 00bf18b0'.split(); fresh(*R)
D='#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_CURRENTINTERPOLATE'
for a in R: sub(a,(r'^'+D+r'\b.*$',lambda m:m[0]+'\n'+D+'_PRIVATE'))
