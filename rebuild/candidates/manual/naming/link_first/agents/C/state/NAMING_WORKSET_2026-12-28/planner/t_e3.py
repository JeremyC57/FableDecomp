t=open('apply.py').read()
a="""    if q['text'] is None:return q
    a=AU.get(f);same=a and md(q['text'].replace('\\r\\n','\\n'))==a[0]
"""
assert t.count(a)==1
t=t.replace(a,"""    a=AU.get(f)
    if q['text'] is None and not(a and a[0]=='-'):return q
    same=a and (a[0]=='-' and q['text'] is None or q['text'] is not None and md(q['text'].replace('\\r\\n','\\n'))==a[0])
""")
b="    if '<<<<<<< ' not in q['text'] and";assert t.count(b)==1
t=t.replace(b,"    if q['text'] is not None and '<<<<<<< ' not in q['text'] and")
open('apply.py','w').write(t);import ast;ast.parse(t)
