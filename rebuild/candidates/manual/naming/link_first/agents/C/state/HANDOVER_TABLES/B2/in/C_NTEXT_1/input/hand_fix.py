"""0057a5a5 names a variable of an unnamed namespace, whose hash depends on the path of the source: in one tree HEAD's object and the kit's have the same name, so the line made from two trial trees goes away"""
import os
p=os.path.dirname(os.path.abspath(__file__))+'/HAND.tsv'; l=open(p).read().split('\n'); open(p,'w').write('\n'.join(x for x in l if '?A0x' not in x))
