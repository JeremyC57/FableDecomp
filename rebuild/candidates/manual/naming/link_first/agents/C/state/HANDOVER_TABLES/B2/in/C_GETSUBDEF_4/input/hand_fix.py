# drops the name pairs of an unnamed namespace: that name holds the path of the file and is no name that the kit gives
import os
f=os.path.join(os.path.dirname(os.path.abspath(__file__)),'HAND.tsv'); t=[l for l in open(f) if '?A0x' not in l]; open(f,'w').writelines(t)
