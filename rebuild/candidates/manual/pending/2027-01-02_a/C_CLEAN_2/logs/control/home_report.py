"""home_report.py KITDIR : home_change.py --report over the seven rows, HEAD object against new object (both directions: strong to pick-any and pick-any to strong)"""
import os,sys,subprocess,mkt; K=mkt.K; o=K+'o/'
NM={'00443e20':'??1CSubtitleRenderer@@UAE@XZ','0043a570':'??1CPlayerGui@@UAE@XZ','00444f20':'??_GCPlayerGui@@UAEPAXI@Z','004405d0':mkt.B%(mkt.ST,mkt.ST),'00440650':mkt.B%(mkt.SM,mkt.SM),'00440cb0':mkt.LI%(mkt.ST,mkt.ST),'00440d40':mkt.LI%(mkt.SM,mkt.SM)}
open(o+'measure.tsv','w').write(''.join('%s\t%s\t%s\t%s\t%s\n'%(a,o+('h_00443e20' if a=='00443e20' else 'head')+'.obj',o+('n_00443e20' if a=='00443e20' else 'new')+'.obj',n,n) for a,n in NM.items()))
r=subprocess.run(['python3',mkt.W+'tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/home_change.py','--report',sys.argv[1],o+'measure.tsv'],capture_output=True,text=True); print((r.stdout+r.stderr).strip()); print('rc',r.returncode,'rows',len(NM))
