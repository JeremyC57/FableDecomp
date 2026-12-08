# scriptform.py: SCRIPT_ALLOC_FORM.tsv for the BEH level-script Alloc classes: FableWin S_FRAMEPROC "marked inline" flag of <C>::Alloc,
# FableWin line-table file:line, Ego_d (raw C13 lines via the pass 30 egod_proc / egod_lines scanners) file id:line, chosen form.
import os,re,subprocess,sys
A=os.environ['A']; S=os.environ['S']; W=os.environ['W']
P=W+'/rebuild/candidates/manual/pending/2026-11-27_codex_pass30/tools'; E=S+'/pdb/debug tlc/Ego_d.pdb'
procs=open(A+'/pdb4k/FableWin_alloc_procs.txt').read()
lines=open(A+'/pdb4k/FableWin_lines.txt').read().splitlines()
flags={}; addr={}
cur=None
for l in procs.splitlines():
    m=re.search(r'S_[GL]PROC32 .*`([^`]*)`',l)
    if m: cur=m.group(1); continue
    m=re.search(r'addr = 0002:(\d+)',l)
    if m and cur and cur not in addr: addr[cur]=int(m.group(1))
    m=re.match(r'\s+flags = (.*)',l)
    if m and cur and 'local' not in l and ('inline' in l or 'eh' in l or 'fp' in l) and 'debug start' not in l: flags.setdefault(cur,m.group(1))
def fwline(a):
    h='0002:%08X-'%a
    for i,l in enumerate(lines):
        if h in l:
            j=i-1
            while j>0 and not re.search(r'\(MD5: ',lines[j]): j-=1
            f=lines[j].split(' (MD5')[0].strip().split('\\')[-1]
            ln=lines[i+1].split()[0]
            return f'{f}:{ln}'
    return '-'
pool=[l.rstrip('\n').split('\t') for l in open('/home/user/FableDecomp/rebuild/candidates/manual/pending/2026-12-06_alloc_factories/POOL_BEH.tsv')][1:]
b={}
for bd in ('b9','b10'):
    for l in open(f'{A}/batches/{bd}/spec.tsv'): b[l.split('\t')[0]]=bd
out=['class\taddress\tFableWin_marked_inline\tFableWin_file_line\tEgo_d_fileid_line\tchosen_form\tnote']
for r in pool:
    if not r[2].startswith('NScript::') or int(r[1])>40: continue
    q=r[2]+'::Alloc'; fl=flags.get(q,'NOT_FOUND'); inl='yes' if 'marked inline' in fl else ('no' if fl!='NOT_FOUND' else 'not found')
    fwl=fwline(addr[q]) if q in addr else '-'
    eg='-'
    pr=subprocess.run(['python3','-I',P+'/egod_proc.py',E,q],capture_output=True,text=True,timeout=300).stdout
    m=re.search(r'proc off=(\d+) seg=(\d+) len=(\d+)',pr)
    if m:
        lo=subprocess.run(['python3','-I',P+'/egod_lines.py',E,m.group(2),m.group(1),m.group(3)],capture_output=True,text=True,timeout=300).stdout
        fm=re.search(r'file id (\d+)',lo); lm=re.search(r'^\+0000\t(\d+)',lo,re.M)
        if fm and lm: eg=f'{fm.group(1)}:{lm.group(1)}'
    form='in-class (AUTH30 R2 / nf88)' if inl=='yes' else ('out-of-line (landed level-script form)' if inl=='no' else 'undecided')
    note=('graded '+b[r[0]]) if r[0] in b else 'not graded this round'
    out.append(f'{r[2]}\t0x{r[0].upper()}\t{inl} ({fl})\t{fwl}\t{eg}\t{form}\t{note}')
    print(out[-1],flush=True)
open(A+'/SCRIPT_ALLOC_FORM.tsv','w').write('\n'.join(out)+'\n')
