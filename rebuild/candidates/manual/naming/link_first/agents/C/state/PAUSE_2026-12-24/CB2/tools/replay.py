import pickle,re,subprocess,sys,os
o=pickle.load(open(os.environ['L']+'/cmds.pkl','rb'))
for k in (324,342,345,353,357,358,359):
    c=o[k][1]
    if k==353: s=re.search(r"(sed -i 's/\^#define FABLE_RETAIL_CVERTEXBUFFERWIN32.*?_00bc4d90\.cpp\))",c).group(1); r=subprocess.run(['bash','-c',s]); print(k,'sed',r.returncode); continue
    if k==359: r=subprocess.run([sys.executable,os.environ['L']+'/tools/pm_thin.py']); print(k,r.returncode); continue
    b=re.search(r"python3 - <<'E'\n(.*?)\nE\n",c,re.S).group(1); r=subprocess.run([sys.executable,'-'],input=b,text=True,capture_output=True); print(k,r.returncode,r.stderr[-300:])
