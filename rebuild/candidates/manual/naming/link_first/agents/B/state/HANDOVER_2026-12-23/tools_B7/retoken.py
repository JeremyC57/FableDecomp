# retoken.py KDIR : before a rebuild, the filled EXPECTED_MOVES block of KDIR/README.md becomes the tokens again
import re,sys
p='LANEROOT/p9_b7/%s/README.md'%sys.argv[1]; t=open(p).read(); n,c=re.subn(r'\*\*EXPECTED_MOVES \(\d+\)\.\*\*\n(?:- .*\n)+(?:Nothing gets worse\.)?','**EXPECTED_MOVES (__NM__).** __MOVES__',t); print('retoken',c); open(p,'w').write(n)
