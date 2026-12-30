# Leaf lines of names in an unnamed namespace: the whole symbol of KIT.tsv's self line, number included (step 4 of the check refuses a short form, the tracker an empty number); the builder puts in the number of the landed path
import glob,re,os
L={l.split('\t')[0]:l.split('\t')[5] for l in open('in/C_ONE_08/KIT.tsv') if l.split('\t')[2:3]==['self'] and '?A0x' in l}
L['00979910']='?IsInMeleeWithCombatWheelAttackers@?A0x97b361d0@@YI_NABVCThingCreatureBase@@@Z'   # its own name stands at HEAD, no self line
for a,w in L.items():
    for p in glob.glob('w/C_ONE_08/rebuild/src/compiled/*/*/*_%s.cpp'%a)+glob.glob('w/C_ONE_08/one/src/**/*%s*.cpp'%a,recursive=True)+(['in/C_ONE_08/src/%s.cpp'%a] if os.path.exists('in/C_ONE_08/src/%s.cpp'%a) else []):
        b=open(p,'rb').read(); n,k=re.subn(rb'(?m)^// Leaf:[^\r\n]*',lambda m:b'// Leaf: '+w.encode(),b,count=1); assert k==1,p; open(p,'wb').write(n); print(p,b!=n)
