import os,re,sys
d=os.environ['S']+'/census/cache'
n=0
for f in os.listdir(d):
    p=d+'/'+f
    if not os.path.isfile(p): continue
    t=open(p,errors='replace').read()
    if '??_GCScriptThing@@UAEPAXI@Z' in t and ('??_GCIsThingConscious@NScript' in t or '??_GCIsThingAlive@NScript' in t):
        l=[x[:170] for x in t.splitlines() if re.search(r'\?\?_G(CScriptThing@@|CIsThing(Conscious|Alive)@NScript)',x)]
        print(f,' || '.join(l)[:420]); n+=1
print(n)
