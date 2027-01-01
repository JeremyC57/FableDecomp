import re,sys
B=[];cur=None
for l in open('w/J/unrun.txt',encoding='latin1'):
    if l.startswith('== '): cur=[l.rstrip()]; B.append(cur)
    else: cur.append(l.rstrip())
T=re.compile(r'(call (\?\?2@YAPAXI@Z|_malloc)[^=]*test eax, eax[^=]*(je|jne) )|(lea (e..), \[[^\]]*\][^=]*test \5, \5[^=]*je )|(_puts ; )')
c0=0
for b in B:
    r=[x for x in b[1:] if not T.search(x)]; ins='inside:' in b[0]
    if not r and not ins: c0+=1; print('OK0',b[0][3:110]); continue
    print(b[0][:330]); [print(x[:230]) for x in r[:6]]; 
    if len(r)>6: print('   .. %d more'%(len(r)-6))
print(c0)
