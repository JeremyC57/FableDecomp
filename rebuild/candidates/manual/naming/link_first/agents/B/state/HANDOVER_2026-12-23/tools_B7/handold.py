# handold.py KDIR.. : HAND lines whose old name is not in the row's HEAD object hh/<row>.obj any more, or whose new name is not in no/<row>.obj
import sys,subprocess,re
NA=lambda s: re.sub(r'\?A0x[0-9a-f]{8}','?A0x',s)   # hash of the compile folder (EXTRA_RULES 2026-11-20)
B='LANEROOT/p9_b7/'
def syms(p): return {NA(l.split(' ')[-1]) for l in subprocess.run(['llvm-nm',p],capture_output=True,text=True).stdout.split('\n') if l}
for k in sys.argv[1:]:
    C={}; n=0
    for l in open(B+k+'/HAND.tsv').read().rstrip('\n').split('\n')[1:]:
        r,o,w,t=l.split('\t')[:4]
        for d,s in (('hh',o),('no',w)):
            key=(d,r)
            if key not in C: C[key]=syms(B+k+'/'+d+'/'+r+'.obj')
            if NA(s) not in C[key]: print(k,d,r,'lacks',s[:200],t); n+=1
    print(k,'handold',n,'lines')
