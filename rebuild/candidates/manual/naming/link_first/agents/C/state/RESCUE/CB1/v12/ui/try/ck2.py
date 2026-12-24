import os,sys
sys.path.insert(0,os.environ['L']+'/t')
from lib import *
import cmpx
for k in sys.argv[1:]:
    for a,s in (('0054f6e0','??1CText@NUISystem@@UAE@XZ'),('0041947a','?Reset@?$CCountedPointer@VCFontBank@@@@QAEXPAVCFontBank@@@Z'),('004057a0','?ReleaseData@?$CCountedPointer@VCFontBank@@@@QAEXXZ')):
        print(k,a,cmpx.cmpr(a,os.path.dirname(sys.argv[0])+'/%s.obj'%k,s))
