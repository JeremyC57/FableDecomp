# drops the lines whose two names differ only in the number of the unnamed namespace, which follows the path of the source
import re,os
p=os.path.dirname(os.path.abspath(__file__))+'/HAND.tsv';n=lambda s:re.sub('A0x[0-9a-f]{8}','A0x',s)
L=open(p).read().split('\n');open(p,'w').write('\n'.join(l for l in L if len(l.split('\t'))<4 or n(l.split('\t')[1])!=n(l.split('\t')[2])))
