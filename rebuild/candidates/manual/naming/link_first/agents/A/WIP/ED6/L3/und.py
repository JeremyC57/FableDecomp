import os,sys
src=open(os.environ['S']+'/keep/ED6/e/tLEFT1.py').read(); i=src.index("# ---- the profile manager's display modes"); exec(src[:i].replace("P='w/LEFT1'","P='w/LEFT3'"))
for a in sys.argv[1:]:
    p='w/LEFT3/on/obj/%s.obj'%a
    print('##',a); print('\n'.join('   '+s[:190] for s in undefined(p)) if os.path.exists(p) else '  no object yet')
