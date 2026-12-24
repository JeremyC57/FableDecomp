import os,sys
sys.path.insert(0,os.environ['L']+'/t')
from lib import *
import cmpx
for o,syms in ((('eA','eC'),[('0054e0b0','??0CFrontEndButton@NUISystem@@QAE@J@Z'),('00429b72','??1?$CCountedPointer@VCAction@NUISystem@@@@QAE@XZ')]),(('fA','fB'),[('0054f6e0','??1CText@NUISystem@@UAE@XZ'),('0041947a','?Reset@?$CCountedPointer@VCFontBank@@@@QAEXPAVCFontBank@@@Z')])):
  for k in o:
    for a,s in syms:
      try: print(k,a,cmpx.cmpr(a,os.path.dirname(sys.argv[0])+'/%s.obj'%k,s),s[:60])
      except Exception as e: print(k,a,'ERR',repr(e)[:80],s[:60])
