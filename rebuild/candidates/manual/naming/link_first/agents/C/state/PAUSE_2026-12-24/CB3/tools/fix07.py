import os
L=os.environ['L']; p=os.environ['KITS']+'/C_SCRIPTTAB_07/README.md'; t=open(p).read()
def r(a,b):
    global t; assert t.count(a)==1,(t.count(a),a); t=t.replace(a,b)
r("what they do differently was not run.","what they do differently was not run. The 5 copies of `??_GCScriptThing` stand in slot 0 of the class table of `CScriptThing` in the same object, so they are used and stay open work. Nothing in their objects refers to the three constructors.")
r("## 3. Counts","## Include rows outside the kit\n\n"+open(L+'/nv/tp07.txt').read().splitlines()[-1]+"\n\n## 3. Counts"); open(p,'w').write(t)
q=L+'/gq.txt'; x=open(q).read().split('\n'); i=len(x)-1-x[::-1].index('C_SCRIPTTAB_07'); x.pop(i); x.insert(len(x)-1-x[::-1].index('C_TABSWITCH_1'),'C_SCRIPTTAB_07'); open(q+'.n','w').write('\n'.join(x)); os.replace(q+'.n',q); print(x[14:])
