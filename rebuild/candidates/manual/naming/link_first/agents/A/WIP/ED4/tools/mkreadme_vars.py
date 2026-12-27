"""mkreadme_vars.py KEEPFOLDER : the per-line table of a variables kit from HAND.tsv (llvm-undname), to stdout"""
import sys,subprocess,csv,os
H=list(csv.DictReader(open(os.environ['KEEP']+'/'+sys.argv[1]+'/HAND.tsv'),delimiter='\t',quoting=3))
def u(n):
    if n.startswith('??_C@'): return '"" (a literal of its own)'
    o=subprocess.run(['llvm-undname',n],capture_output=True,text=True).stdout.strip().split('\n')[-1]
    for w in ('public: ','private: ','protected: ','__thiscall ','__cdecl ','__fastcall ','class ','struct ','static '): o=o.replace(w,'')
    return o
print('| row | name in the code at HEAD | now | Fable.exe |\n|---|---|---|---|')
for r in sorted(H,key=lambda r:(r['target'],r['owner'])): print('| 0x%s | `%s` | `%s` | 0x%s |'%(r['owner'].upper(),u(r['old']),u(r['new']),r['target'].upper()))
