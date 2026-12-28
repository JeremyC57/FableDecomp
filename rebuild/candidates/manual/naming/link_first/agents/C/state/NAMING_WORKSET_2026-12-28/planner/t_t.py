from gent import *
import random,difflib,os
random.seed(int(os.environ.get('SD','1')))
H={f:v for f,v in how().items() if '/tests/' in f and Q.fa(f)};n=collections.Counter();K=[]
for f in H:
    x=ready(f) or Q.wt(f)
    if not x:n['no text']+=1;continue
    M=wmap({l[0] for l in H[f]});y=apply_(x,M,{},None,None,None) if M else x
    n['changed' if y!=x else 'same','map' if M else 'no map']+=1;K.append((f,M,x,y))
print(n)
for f,M,x,y in random.sample(K,14):
    print('###',Q.fa(f),M);
    for l in H[f][:3]:print('   L',l[0],l[2][:230])
    for l in list(difflib.unified_diff(x.split('\n'),y.split('\n'),n=0,lineterm=''))[2:10]:print('     ',l[:170])
