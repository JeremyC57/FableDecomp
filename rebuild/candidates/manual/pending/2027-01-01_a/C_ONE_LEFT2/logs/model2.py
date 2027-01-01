"""model2.py : MODEL_TESTS reasons of C_ONE_LEFT2 (repeatable)"""
import os
S=os.environ['S']; p=S+'/lanes/ED2/kit_C_ONE_LEFT2/extra/MODEL_TESTS.tsv'; L=open(p).read().split('\n')
B='own function byte for byte as at HEAD; only switches of stlport/fable_map.h change, so that copies go; the test holds its own copy of the function'
R={a:B for a in '00d11930 00d2d930 00d4dea0 00d52e90 00d58490 00d5ae70 00d5e0c0 00d6d670 00d77690 00d8abf0 00d8bcd0 00d92940 00d93c30 00d95910 00db97a0 00dbb310 00ddf090 00e25f70 00ce7670 00d29880 00dc1770 00e27e90'.split()}
R.update({a:'own function byte for byte as at HEAD; the copy of 0x004115A0 takes the form of its home; the test holds its own copy of the function' for a in ('005a04f7','0059b79a','0065a075')})
R.update({a:'own function byte for byte as at HEAD; the string class comes from fable_string.h; the test holds its own copy of the function' for a in ('00475026','0047550f')})
for i,l in enumerate(L):
    q=l.split('\t')
    if q[0] in R: L[i]='\t'.join((q[0],'HEAD',R.pop(q[0])))
own={l.split('\t')[0] for l in open(S+'/lanes/ED2/n1/w/LEFT2/tests.tsv') if l.split('\t')[1]=='PASS with object'}; assert set(R)<=own,R   # a HEAD test that links the row's object needs no line
open(p,'w').write('\n'.join(L)); print('model2 ok')
