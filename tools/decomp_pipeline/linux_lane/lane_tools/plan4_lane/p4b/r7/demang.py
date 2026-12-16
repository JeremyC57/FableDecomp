import json, subprocess, re
res = json.load(open("c5_rb.json"))
syms = sorted({s["s"] for r in res for s in r["sp"]})
out = subprocess.run(["llvm-undname"], input="\n".join(syms)+"\n", capture_output=True, text=True).stdout
# llvm-undname echoes input line then demangled? check format
open("undname_raw.txt","w").write(out)
