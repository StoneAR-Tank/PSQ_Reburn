import os,subprocess as sp
for i in [1,2,0]:
 sp.run(['PSQ-Yarin-BONOBODY.exe','--sample',f's{i}','640','360','0','0','0','3.4','4.9','5.2','5.4','6.3','7.85','9.8'],env=dict(os.environ,WING=str(i)),check=True)
