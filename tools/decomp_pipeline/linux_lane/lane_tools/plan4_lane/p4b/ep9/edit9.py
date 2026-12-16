# edit9.py : write the GScratchBuffer respell edits (initializer 0x01224270 datum + every binder / test of g_ScratchBuffer) into ep9/edits
# run from the clean worktree root at the tip
import os, re, subprocess
S=os.environ['S']; E=S+'/p4b/ep9/edits'
def head(p): return subprocess.run(['git','show','HEAD:'+p],capture_output=True).stdout.decode('utf-8')
files=subprocess.run(['git','grep','-l','-E',r'g_ScratchBuffer|CUnprovenGlobal_013CB498','HEAD','--','rebuild/src','rebuild/tests'],capture_output=True,text=True).stdout.split()
files=[f.split(':',1)[1] for f in files]
skip={'rebuild/src/compiled/00/9f/CScratchBuffer_Uninitialise_009f4950.cpp','rebuild/src/compiled/00/9f/CScratchBuffer_Unlock_009f49a0.cpp'}  # comment-only, not binders
INIT='rebuild/src/compiled/01/22/StaticInitialization_InitializeCUnprovenGlobal013CB498_01224270.cpp'
NOTE=("\n// Naming (P4B_EP9, 2026-12-16): datum 0x013CB498 ?CUnprovenGlobal_013CB498@@3VCScratchBuffer@@A -> ?GScratchBuffer@@3VCScratchBuffer@@A: Ego_r\n"
      "//   (.\\Release\\lib_global_data.obj procs 4 / 6) and FableWin (.\\Debug\\lib_global_data.obj procs 5 / 10) both name this initializer\n"
      "//   `dynamic initializer for 'GScratchBuffer'` and its atexit destructor, and Ego_d carves the PUB32 ?GScratchBuffer@@3VCScratchBuffer@@A\n"
      "//   (the GInkeyBuffer pattern of the same object, NF495). Every binder of 0x013CB498 now spells GScratchBuffer (was g_ScratchBuffer).\n")
out=[]
for f in sorted(files):
    if f in skip: continue
    t=head(f); n=re.sub(r'\bg_ScratchBuffer\b','GScratchBuffer',t)
    n=n.replace('?g_ScratchBuffer@@3VCScratchBuffer@@A','?GScratchBuffer@@3VCScratchBuffer@@A')
    n=re.sub(r'\bCUnprovenGlobal_013CB498\b','GScratchBuffer',n)
    if f==INIT:
        n=n.replace(' Original global spelling unproven, descriptive name retained.',' Global spelling GScratchBuffer (two PDBs; see Naming below).')
        n=n.rstrip('\n')+'\n'+NOTE.lstrip('\n')
    if n!=t:
        d=os.path.join(E,f); os.makedirs(os.path.dirname(d),exist_ok=True); open(d,'w',encoding='utf-8',newline='').write(n); out.append(f)
print(len(out)); print('\n'.join(out))
