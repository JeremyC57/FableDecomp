import sys,glob; sys.path.insert(0,'SCRATCH/lanes/CB3/in/C_NEWROWS_1/control'); import fill_bytes as F
def get(o,s):
    d,sec,sy=F.read(o)
    for x in sy.values():
        if x[0].startswith(s) and x[2]>0:
            h=sec[x[2]-1]; return h[3],d[h[4]:h[4]+h[3]].hex()[:80]
for s,home,rows in (('??$GetDefaultVal@VCCharString@@@CPersistContext','0040e1e0',['0047f58b','00597228']),('?IsIncludedInThingScans@CThing@@QBE_NXZ','0048bc40',['00659800','0065f744']),('??$__copy@PAV?$CIntelligentPointer@VCThing@@@@PAV1@H@std','004aa610',['004ac0f0']),('??0?$vector@V?$CIntelligentPointer@VCThing@@@@V?$allocator@V?$CIntelligentPointer@VCThing@@@@@std@@@std@@QAE@ABV01','0062ed40',['006c3e80'])):
    print(home,get('SCRATCH/lanes/CB3/nx1/obj/%s.obj'%home,s))
    for r in rows:
        for o in glob.glob('SCRATCH/lanes/CB3/nv/vtp/*/[hn]/%s.obj'%r)+glob.glob('SCRATCH/lanes/CD2/*/obj/[hn]/%s.obj'%r)+glob.glob('SCRATCH/cr/tmp1/ord/tc/*/%s*.obj'%r): print('   ',o[60:],get(o,s))
