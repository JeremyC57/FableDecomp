import os
S=os.environ['S']; src=open(S+'/keep/ED6/cmp3.py').read(); exec(src[:src.index('\nimport re')])
for a in('00bee710','006cb170'):
    F=funcs(S+'/lanes/ED2/n1/w/q1/on/obj/%s.obj'%a)
    for k,v in F.items():
        for o,r in v[2]:
            if 'uninit' in r or r=='?'  : print(a,k[:60],hex(o),r)
