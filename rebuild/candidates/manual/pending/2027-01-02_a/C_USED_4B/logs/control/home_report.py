"""home_report.py KITDIR : home_change.py --report over the rows of the kit, HEAD object against new object (both directions: strong to pick-any and pick-any to strong)"""
import os,sys,glob,subprocess; W=os.environ['W'].rstrip('/')+'/'; K=os.environ['L']+'/kit_C_USED_4B/'; o=K+'o/'
KD=sys.argv[1]   # before mkt, which sets sys.argv
NM={'006773f0':('?Transfer@CActionUseDef@@UAEXAAVCPersistContext@@@Z',)*2}
open(o+'measure.tsv','w').write(''.join('%s\t%s\t%s\t%s\t%s\n'%(a,o+'h_%s.obj'%a,o+('00676be0' if a=='00676ad0' else a)+'.obj',h,n) for a,(h,n) in NM.items()))
r=subprocess.run(['python3',W+'tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/home_change.py','--report',KD,o+'measure.tsv'],capture_output=True,text=True); print((r.stdout+r.stderr).strip()); print('rc',r.returncode,'rows',len(NM))
