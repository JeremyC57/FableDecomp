# cc1.py <src.cpp> <out.obj> [flags...]: compile one TU with VC7.1 as the grader does (row defines, repo include + overlay env
# FABLE_HDR_OVERLAY), flags default /O2 /Oy /W3. Waits while LANDING_IN_PROGRESS exists. Run from W.
import sys,os,subprocess,time
W=os.environ["W"]; src,o=os.path.abspath(sys.argv[1]),os.path.abspath(sys.argv[2]); os.chdir(W); sys.path.insert(0,"tools/decomp_pipeline")
import verify_and_land as V
while os.path.exists(os.environ["S"]+'/LANDING_IN_PROGRESS'): time.sleep(60)
fl=sys.argv[3:] or V.BASE_FLAGS
e=V.env(); args=["/nologo","/c"]+fl+V.ROW_DEFINES+[f"/Fo{o}",src]
r=subprocess.run(["timeout","200"]+([V.WINE] if V.WINE else [])+[str(V.CL_EXE)]+V.tool_args(args),capture_output=True,text=True,env=e)
print(r.stdout[-2000:]); print("OK" if os.path.exists(o) else "NOOBJ")
