#!/usr/bin/env python3
import subprocess,os
r=subprocess.run(["python3",os.environ["L"]+"/tools/tabreadme.py","C_SUBCOMP_1"],capture_output=True,text=True); print(r.stdout,r.stderr); r.returncode and exit(1)

R=os.environ["L"]+"/r/C_SUBCOMP_1/"; D={}; exec(open(R+"rd.py").read(),D); t=open(R+"readme.txt").read(); a="\n[more]\n"; assert t.count(a)==1
open(R+"readme.txt","w").write(t.replace(a,"\n\n"+D["TOP"]+a))   # "On top" (main, 2026-12-27) behind the intro
