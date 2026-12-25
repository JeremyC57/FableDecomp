import subprocess,sys,os
D=os.environ['L']+'/v12/pk1/'; C='tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/comdat_cmp.py'
R={'00c2bcf0':('CEmitterCreateEntryVisitor','?Register@CDispatcherB_00c2c7e0@@QAEXPAUCEvent_00c2c7e0@@@Z','PAX'),'00c2bd40':('CEmitterDestroyEntryVisitor','?Handle@CAgentB_00c2c8f0@@QAEXPAUCEvent_00c2c8f0@@@Z','PAX'),'00c363e0':('CEmitterAddCellVisitor','?PostFinish@CSequenceTrack@@QAEXPAX@Z','PAX'),'00c36340':('CAmbientEmitterUpdateVisitor','?UpdateEmitters@CAmbientZone@@QAEXXZ',''),'00c37bf0':('CAmbientSourceUpdateVisitor','?OnDeactivate@CTextSlider@@QAEXXZ','')}
for a,(c,f,k) in R.items():
    for s in [f,'??1%s@@UAE@XZ'%c,'??_G%s@@UAEPAXI@Z'%c]+(['??0%s@@QAE@PAX@Z'%c] if k else []):
        q=subprocess.run(['python3',C,s,D+'obj/%s.obj'%a,D+'strong/obj/%s.obj'%a],capture_output=True,text=True); print(a,s[:60],(q.stdout+q.stderr).strip().replace('\n',' | ')[:200])
