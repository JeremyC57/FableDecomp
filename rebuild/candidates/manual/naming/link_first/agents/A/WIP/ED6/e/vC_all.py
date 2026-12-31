import os
V=[]
for f in ('vC.py','vC2.py','vC3.py'):
    ns={}; exec(open(os.environ['S']+'/keep/ED6/e/'+f).read(),ns); V+=ns['V']
V+=[('00675e20','one member left out','    persist.Transfer(Short);\n','')]
