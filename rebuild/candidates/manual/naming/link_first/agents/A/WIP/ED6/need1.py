"""need1.py OBJDIR ROWS.. : the symbols the row's object leaves undefined and that its own function or helpers name"""
import sys,subprocess,os
for a in sys.argv[2:]:
    o=subprocess.run(['llvm-nm',sys.argv[1]+'/%s.obj'%a],capture_output=True,text=True).stdout
    print('==',a); print('\n'.join('  '+l.split()[-1] for l in o.splitlines() if ' U ' in l and '__real' not in l))
