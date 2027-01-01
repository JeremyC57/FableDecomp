"""tUI.py : the test of 00429cfb on the row's own object (text of e/tLEFT3.py), into w/UISTATE1/rebuild/tests"""
import os
X=open(os.environ['S']+'/keep/ED6/e/tLEFT3.py').read(); i=X.index("T_=T\n"); j=X.index("T('00429cfb'"); k=X.index("T('0055e7f0'"); exec((X[:i]+X[j:k]).replace('w/LEFT3','w/UISTATE1'))
