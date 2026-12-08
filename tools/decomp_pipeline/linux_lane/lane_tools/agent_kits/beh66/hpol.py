# hpol.py <row.cpp>...: the verify_and_land shared-header policy warnings (strict mode rejects any)
import sys,os,importlib.util
W=os.environ.get('W','/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w23/wt_BEH66')
sys.path.insert(0,W+'/tools/decomp_pipeline'); os.chdir(W)
import verify_and_land as v
for f in sys.argv[1:]:
    s=open(f,encoding='utf-8',errors='replace').read()
    w=[f"{sn}({rel})" for sn,rel in v.shared_header_redefinitions(s)]
    print(os.path.basename(f), 'OK' if not w else 'WARN '+' '.join(w))
