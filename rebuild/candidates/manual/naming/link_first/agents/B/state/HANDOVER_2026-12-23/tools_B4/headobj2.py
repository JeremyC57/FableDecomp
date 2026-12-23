"""headobj2.py FILE.. : HEAD object from a saved HEAD copy (rows whose new text stands in x2) into k10/g/<a>_h"""
import os; os.environ['FABLE_ROOT']='LANEROOT/p9_b4/xh'  # HEAD texts and headers only (tools/syncxh.sh)
import sys; src=open('LANEROOT/p9_b4/x/grade_1.py').read(); src=src[:src.index('def one(a)')]; av=sys.argv[1:]; exec(src)
for f in av:
    a=f[:-4].split('_')[-1]; r=g(a,f,'h'); print(a,r[0],r[2],flush=True)
