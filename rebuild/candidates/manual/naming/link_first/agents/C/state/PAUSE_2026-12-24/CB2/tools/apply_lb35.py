import subprocess,os,sys; sys.exit(subprocess.run(["git","apply",os.environ["L"]+"/lb35.patch"]).returncode)
