"""onets.py TOOLSET src addr workdir flags.. : one.py with the toolset selected first"""
import os,sys,runpy
R=os.environ['FABLE_ROOT']; sys.path.insert(0,R+'/tools/decomp_pipeline'); ts=sys.argv[1]; sys.argv=['one.py']+sys.argv[2:]; a=sys.argv; sys.argv=['x']; import verify_and_land as V; V.use_toolset(ts); sys.argv=a
runpy.run_path(R+'/tools/decomp_pipeline/linux_lane/lane_tools/pk_all/one.py',run_name='__main__')
