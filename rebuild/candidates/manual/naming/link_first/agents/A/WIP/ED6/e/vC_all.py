import os
V=[]
for f in ('vC.py','vC3.py'):
    ns={}; exec(open(os.environ['S']+'/keep/ED6/e/'+f).read(),ns); V+=ns['V']
