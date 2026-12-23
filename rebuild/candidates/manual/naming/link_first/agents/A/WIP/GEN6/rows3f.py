import os; exec(open(os.environ['L']+'/rows3d.py').read().split('# ---- g_SalCaps')[0])
E3='#define FABLE_RETAIL_CSALSW3D_CALCPARAMS\n'
ed('00c42dd0',('extern CEAXManager* g_pEAXManager;                  // 0x0143BB70\n\n',''),("system's +0x18 =\n//   g_pEAXManager 0x0143BB70 and returns it)","context's m_EAX,\n//   0x0143BB58 + 0x18, and returns it)"),('built by 0x00C3DF10 into g_pEAXManager','built by 0x00C3DF10 into CODA.m_EAX'),
 ('if (g_pEAXManager == 0 &&','if (CODA.GetEAX() == 0 &&'),('CEAXBuffer(g_pEAXManager->GetContext()','CEAXBuffer(((CEAXManager*)CODA.GetEAX())->GetContext()'),before='#define FABLE_RETAIL_PASS22_CCODA3D_CREATE\n',add=E3)
