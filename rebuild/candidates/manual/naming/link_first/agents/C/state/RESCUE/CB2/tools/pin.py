# pin.py [-n] FILE.. : edited shared headers against HEAD of wt_cb2_g: a plain FABLE_STATIC_ASSERT that stood at another line at HEAD is respelled FABLE_STATIC_ASSERT_AT(old line, (what pin_asserts.py asks for); -n = only count
import sys,os,difflib
W='/tmp/claude-0/s/912842151751/scratchpad/wt_cb2_g'; n='-n' in sys.argv; T=0
for p in [a for a in sys.argv[1:] if a!='-n']:
    o=os.popen('git -C %s show HEAD:rebuild/include/engine/%s 2>/dev/null'%(W,os.path.basename(p))).read().split('\n')
    if len(o)<2: continue
    t=open(p,encoding='latin-1').read().split('\n'); k=0
    for i,j,c in difflib.SequenceMatcher(None,o,t,autojunk=False).get_matching_blocks():
        if i==j: continue
        for x in range(c):
            if t[j+x].startswith('FABLE_STATIC_ASSERT('): t[j+x]='FABLE_STATIC_ASSERT_AT(%d, '%(i+x+1)+t[j+x][20:]; k+=1
    if k: print(os.path.basename(p),k); T+=k
    if k and not n: open(p,'w',encoding='latin-1').write('\n'.join(t))
print('PIN',T)
