#!/usr/bin/env python3
import subprocess,os
r=subprocess.run(["python3",os.environ["L"]+"/tools/tabreadme.py","C_STREAMTAB_1"],capture_output=True,text=True); print(r.stdout,r.stderr); r.returncode and exit(1)
