"""headline.py KIT...: rows whose own name changes: new name (short) against the first comment line of the kit's source, and comment lines that still hold a class word of the old name"""
import sys,re,pickle,glob,os,subprocess
L='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/'
P=pickle.load(open(sorted(glob.glob(L+'r/pairs_*.pkl'),key=os.path.getmtime)[-1],'rb'))[0]
W=lambda s:set(x for x in re.findall(r'[A-Za-z_]\w{4,}',s) if not re.fullmatch(r'QAE\w*|QBE\w*|PAV\w*|allocator|PAU\w*|pair|std',x))
def und(s): return subprocess.run(['llvm-undname',s],capture_output=True,text=True).stdout.strip().split('\n')[-1]
for K in sys.argv[1:]:
    for a in open(L+f'in/{K}/rows.txt').read().split():
        t=open(L+f'in/{K}/src/{a}.cpp',errors='replace').read(); m=re.search(r'^// Leaf: *(\S+)',t,re.M); old=P.get(a+'#self') or ''
        if not m or m[1]==old or '@' not in m[1]: continue
        o,n=und(old),und(m[1]); gone=W(o)-W(n); com=[l for l in t.split('\n') if l.startswith('//') and 'Leaf' not in l]
        hit=[l for l in com if any(re.search(r'\b'+re.escape(g)+r'\b',l) for g in gone)]
        if hit: print(f'## {K} {a} now {n[:130]} | was {o[:90]}'); [print('   ',l[:230]) for l in hit[:5]]
