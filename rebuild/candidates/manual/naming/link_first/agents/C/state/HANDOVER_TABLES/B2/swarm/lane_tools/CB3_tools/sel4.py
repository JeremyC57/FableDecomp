# the rows of the one-line edit without an RS1 patch, not claimed by A or B, split in kits
import sys,os,subprocess; sys.path.insert(0,os.environ['L']+'/tools'); from rows import *
rows=sorted((C1D|set(C2D))-set(RS1)-OUT-HOLD); print(len(rows)); print('not in C2',len([a for a in rows if a not in C2D]),[a for a in rows if a not in C2D][:60])
open(os.environ['L']+'/k4.txt','w').write('\n'.join(rows[:80])+'\n'); open(os.environ['L']+'/k5.txt','w').write('\n'.join(rows[80:])+'\n')
