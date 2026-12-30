# okform.py LIST : DIFFCOPY_OK.txt in the form that research/outside_ok.py reads ("- home 0xHOME NAME: 0xCOPY, N bytes (..)"); no figure may change (main, 30 Dec, C_NCURE_2)
import re,sys
p=sys.argv[1]; t=open(p).read(); H=[l for l in t.split('\n') if l.startswith('- home')]
u=re.sub(r'(?m)^(- home 0x[0-9A-F]{8} \S+) \((\d+) bytes, link_order\.txt line (\d+)\); copy in (0x[0-9A-F]{8}) \((\d+) bytes, line ([^)]*)\)\.',r'\1: \4, \5 bytes (home \2 bytes; link_order.txt line of the home \3, of the copy \6).',t)
N=[l for l in u.split('\n') if l.startswith('- home')]; g=lambda l:sorted(re.findall(r'0x[0-9A-Fa-f]{8}|(?<![\w?$@])\d+(?![\w?$@])|\?\S+?(?=:? )',re.sub(r':(?= )','',l.replace(',','').replace(';','').replace('(','( '))))
bad=[l for l in N if not re.match(r'- home 0x[0-9A-F]{8} \S+: 0x[0-9A-F]{8}, \d+ bytes',l)]; dif=[a for a,b in zip(H,N) if g(a)!=g(b)]
print('lines',len(H),'not in the form',len(bad),'figures changed',len(dif)); [print(' ',l[:200]) for l in (bad+dif)[:4]]
if bad or dif or len(H)!=len(N): sys.exit(1)
open(p,'w').write(u); print('written',p)
