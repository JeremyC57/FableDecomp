"""variants676.py : wrong variants of 0x00676BE0; every one has to fail the test of the row"""
import os,sys,glob,re,shutil; sys.argv=sys.argv[:1]; sys.path.insert(0,os.environ['KEEP']); from lib7 import *
K=L7+'kit_C_USED_1/'; n='rebuild/src/compiled/00/67/CThingBaseDef_Transfer_00676be0.cpp'; T=open(K+'st/'+n,newline='').read()
V={'no binary load':('traits.TransferBinaryIn(*PLoadStream, value)','(void)0'),'no binary save':('traits.TransferBinaryOut(*PSaveStream, value)','(void)0'),'save writes in every other mode':('case MODE_SAVE_BINARY:','default:'),
 'no name check':('    CheckCRC("");\n',''),'two members swapped':('context.Transfer(Health);\n    context.Transfer(MinHealth);','context.Transfer(MinHealth);\n    context.Transfer(Health);'),
 'last member missing':('    context.Transfer(DefaultScriptData);\n',''),'another default':('"DrawWeaponTrails", flag, true','"DrawWeaponTrails", flag, false'),'bit not written back':('        LevelLess = flag;\n',''),
 'component set after the bits':None,'one bit twice':('bool flag = IsDrawable;','bool flag = IsDrawableInEditor;')}
for lab,e in V.items():
    st=K+'v/676'; shutil.rmtree(st,ignore_errors=True); shutil.copytree(K+'st/rebuild/include',st+'/rebuild/include')
    for f in (n,n.replace('/src/compiled','/tests').replace('.cpp','_test.cpp')): os.makedirs(os.path.dirname(st+'/'+f),exist_ok=True); shutil.copy(K+'st/'+f,st+'/'+f)
    t=T
    if e: assert e[0] in t,lab; t=t.replace(*e)
    else: a='    context.Transfer(Components);\n'; b='    context.Transfer(GroupDef);\n'; assert a in t and b in t; t=t.replace(a,'').replace(b,a+b)
    open(st+'/'+n,'w',newline='').write(t); assert not comp(st,['00676be0'],st+'/on'),lab
    subprocess.run(['nice','-n','10','python3',os.environ['KEEP']+'/tt7.py',st,'00676be0'],capture_output=True,env=os.environ)
    print('%-34s 00676be0:%s'%(lab,open(st+'/tests.tsv').read().split('\t')[1].split()[0]),flush=True)
shutil.rmtree(K+'v/676')
