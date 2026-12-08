# symh.py <pattern> obj...: symeq-style hash (symdiff.py's) of every function symbol containing <pattern> in each object
import sys,importlib.util
spec=importlib.util.spec_from_file_location("sd","/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w23/agentDEF56/gen/symdiff_lib.py"); sd=importlib.util.module_from_spec(spec); spec.loader.exec_module(sd)
for o in sys.argv[2:]:
    for k,v in sd.funcs(o).items():
        if sys.argv[1] in k: print(f"{v}\t{o.split('/')[-1]}\t{k[:90]}")
