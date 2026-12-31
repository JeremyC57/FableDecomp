import os
V=[]
for f in ('vD1.py','vD2.py','vD3.py','vD4.py'):
    ns={}; exec(open(os.environ['S']+'/keep/ED6/e/'+f).read(),ns); V+=ns['V']
V+=[('00675e20','one member left out','    persist.Transfer(Short);\n','')]
