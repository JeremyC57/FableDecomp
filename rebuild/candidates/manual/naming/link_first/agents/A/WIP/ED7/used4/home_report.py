"""home_report.py KITDIR : home_change.py --report over the rows of the kit, HEAD object against new object (both directions: strong to pick-any and pick-any to strong)"""
import os,sys,glob,subprocess; W=os.environ['W'].rstrip('/')+'/'; K=os.environ['L']+'/kit_C_USED_4/'; o=K+'o/'; D='??1?$CPersistTraits@VCThingComponentSet@@@@QAE@XZ'
KD=sys.argv[1]   # before mkt, which sets sys.argv
import mkt; NM={a:(v[1],v[1]) for a,v in mkt.NAME.items()}; NM['00676be0']=('?Transfer@CThingBaseDef@@UAEXAAVCPersistContext@@@Z',)*2; NM['00676ad0']=('?CThingComponentSet_dtor@@YIXPAVCThingComponentSet@@@Z',D)
NM['00452045']=(mkt.ONE['E'][1],)*2; NM['0040fef0']=('?TransferBinaryIn@?$CPersistTraits@W4ETutorialCategory@@@@QAEXAAVCMemoryDataInputStream@@AAW4ETutorialCategory@@@Z',)*2
NM['00450ba0']=('??1CThingComponentSet@@QAE@XZ',)*2
NM.pop('006773f0',None)   # left for a later kit
open(o+'measure.tsv','w').write(''.join('%s\t%s\t%s\t%s\t%s\n'%(a,o+'h_%s.obj'%a,o+('00676be0' if a=='00676ad0' else a)+'.obj',h,n) for a,(h,n) in NM.items()))
r=subprocess.run(['python3',W+'tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/home_change.py','--report',KD,o+'measure.tsv'],capture_output=True,text=True); print((r.stdout+r.stderr).strip()); print('rc',r.returncode,'rows',len(NM))
