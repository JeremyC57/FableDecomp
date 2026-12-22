"""kt_ts.py TOOLSET KIT : run kit_tests.py with the rows' catalog toolset (kit_tests.py itself reads the flags but not `Compiler`; the gate reads both)"""
import sys,os,runpy
W=os.environ['W']; os.environ['FABLE_ROOT']=W; os.environ['C32X_TOOLSET']=sys.argv[1]; sys.path.insert(0,W+'/tools/decomp_pipeline')
t,k=sys.argv[1:3]; sys.argv=['x']; import verify_and_land as V; V.use_toolset(t)
p=W+'/tools/decomp_pipeline/linux_lane/lane_tools/link_first/coordinator/kit_tests.py'; sys.argv=[p,k]; print('# kit_tests.py run with the toolset',t,'(the catalog Compiler of every row in this kit)',flush=True); runpy.run_path(p,run_name='__main__')
