"""thinof.py LST: landed rows outside LST whose file includes a landed text of a row in LST (`row of parent`). The builder joins them to the kit by itself; taken.py and the claims need them named."""
import re,sys,subprocess,os
W=os.environ.get('W') or '/tmp/claude-0/s/912842151751/scratchpad/wt_coord'
k=set(open(sys.argv[1]).read().split())
for l in subprocess.run(['grep','-rE','#include "\\.\\./src/compiled/',W.rstrip('/')+'/rebuild/src/compiled','--include=*.cpp'],capture_output=True,text=True,encoding='latin1').stdout.split('\n'):
    m=re.search(r'_([0-9a-f]{8})\.cpp:.*_([0-9a-f]{8})\.cpp"',l)
    if m and m[2] in k and m[1] not in k: print(m[1],'of',m[2])
