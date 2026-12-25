S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; C=$L/r/C_CAMTAB_1; . $L/e.sh; export FABLE_EXE; cd $S/wt_cb2_h
python3 - <<'Q'
import re,subprocess,os
exec(open('/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_CAMTAB_1/mkthin.py').read().split("if __name__")[0])
for a,p,n in T:
    r=subprocess.run(['python3','/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/tools/eqretail.py',C+'e/%s.obj'%p,a,re.escape(n)],capture_output=True,text=True).stdout.split('\n')
    x=[l for l in r if l.startswith(n)] or ['NOT IN OBJECT '+n]; print(a,p,x[0][:150])
Q
