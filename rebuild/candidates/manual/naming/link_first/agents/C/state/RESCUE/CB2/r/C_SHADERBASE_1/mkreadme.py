#!/usr/bin/env python3
import subprocess,os
print(subprocess.run(["python3",os.environ["L"]+"/tools/tabreadme.py","C_SHADERBASE_1"],capture_output=True,text=True).stdout)
