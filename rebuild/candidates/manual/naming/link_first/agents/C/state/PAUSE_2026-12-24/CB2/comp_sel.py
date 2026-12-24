import os
L=os.environ['L']; ren=dict(l.strip().split('=',1) for l in open(L+'/comp_ren.txt') if '=' in l)
print(' '.join("'"+a+('='+ren[a] if a in ren else '')+"'" for a in open(L+'/comp1_all.txt').read().split()))
