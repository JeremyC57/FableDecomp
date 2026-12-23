import sys; sys.path.insert(0,'.')
from base import *
lo,hi=(sys.argv[1:]+['0','z'])[:2] if len(sys.argv)>2 else ('0','z')
for r in tsv(ME+'/data/results.tsv'):
    if lo<=r['row']<hi and r['verdict'] not in('PROVEN','nothing to do'):
        n=re.sub(r'[\w]+_00\w{6}\.cpp\(\d+\) : error','E',r['note']); n=re.sub(r'\|\| 00\w{6}: \[bb\] no edit use 00\w{6}: (target_template_class|target_template|target_ctor|virtual_optin_refused)[^|]*','',n)
        n=re.sub(r'(PROVEN in part|no edit) *\|? *(not written: )?','',n); print(r['row'],r['verdict'],n[:260])
