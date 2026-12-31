import os,glob
def V(a):
    t=open(glob.glob(os.environ['N']+'/w/12v/rebuild/src/compiled/*/*/*_%s.cpp'%a)[0],encoding='latin1',newline='').read().replace('\r\n','\n')
    ex=[l for l in t.split('\n') if l.startswith('extern float pints_per_hour') or l.startswith('extern float g_Drunk')][0]; nm=ex.split()[2].rstrip(';')
    r={'head':t}; o='void CTCHeroStats::ProcessDrunkenness()\n{\n'; assert t.count(o)==1
    u=t.replace(ex+'\n','').replace(nm+' @ 0x0137CBD8','pints_per_hour @ 0x0137CBD8')
    b=u.replace(o,o+'    static float pints_per_hour = 1.0f;                // 0x0137CBD8\n').replace(nm+' *','pints_per_hour *'); r['static']=b
    m='    const CGameTimeManager& time_manager'; assert m in u
    r['static_late']=u.replace(m,'    static float pints_per_hour = 1.0f;                // 0x0137CBD8\n'+m).replace(nm+' *','pints_per_hour *')
    return r
