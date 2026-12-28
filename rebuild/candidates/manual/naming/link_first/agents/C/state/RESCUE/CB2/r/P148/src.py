import re,subprocess,sys
P='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/P148/'; s=open(P+'merge.py').read().split("import collections")[0]; exec(s)
def full(sy):
    m=re.match(r'\?\?_[EG](\w+)@',sy)
    d={'?':''}
    m=re.match(r'\?\?1(\w+)@((?:\w+@)*)@',sy)
    if m: q=[x for x in m[2].split('@') if x][::-1]; return '::'.join(q+[m[1],'~'+m[1]])
    m=re.match(r'\?(\w+)@((?:\w+@)*)@',sy)
    return '::'.join([x for x in m[2].split('@') if x][::-1]+[m[1]]) if m else None
names={}
for r in G:
    t,_=text(r); names[r]=leafof(r,t)
    for h,sy in G[r]: names[h]=sy
out=open(P+'src.txt','w')
for a,sy in sorted(names.items()):
    f=full(sy) if sy else None
    if not f: out.write(f'{a}\t{sy}\t-\n'); continue
    r=subprocess.run(['python3','tools/decomp_pipeline/linux_lane/lane_tools/coordinator/srclines.py',S+'pdb/debug tlc/FableWin.pdb',S+'pdb/debug tlc/FableWin.exe','ghidra_out/fablewin_obj_functions.tsv',f],capture_output=True,text=True,stdin=subprocess.DEVNULL).stdout.strip().split('\n')
    out.write(f'{a}\t{f}\t'+' || '.join(sorted(set(re.sub(r' \d+ [0-9a-f]{8} ',' ',x) for x in r)))[:400]+'\n'); out.flush()
