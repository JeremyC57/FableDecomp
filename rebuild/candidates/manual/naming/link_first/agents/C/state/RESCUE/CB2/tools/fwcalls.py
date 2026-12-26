"""fwcalls.py REGEX LEN : the FableWin.exe (debug) body of the first function whose PDB name matches, calls with names; cwd a tree"""
import sys,re,subprocess
S='/tmp/claude-0/s/912842151751/scratchpad/'; N={}
for l in open('ghidra_out/fablewin_pdb_names.tsv',errors='replace'):
    q=l.rstrip('\n').split('\t')
    if len(q)>1: N.setdefault(int(q[0],16),q[1])
a=[k for k,v in N.items() if re.search(sys.argv[1],v)][0]; print(hex(a),N[a])
t=subprocess.run(['python3',S+'lanes/CB2/tools/exedis.py',S+'pdb/debug tlc/FableWin.exe','-',hex(a),sys.argv[2]],capture_output=True,text=True).stdout
for l in t.split('\n')[1:]:
    m=re.search(r'-> (\w+)',l)
    if m: l=l.split(' call')[0]+' call '+N.get(int(m[1],16),m[1])[:170]
    print(l[8:] if '-v' in sys.argv else l)
    if re.search(r'\bret\b',l): break
