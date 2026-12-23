from deps import *
tasks=[]
for p in json.load(open('vs.json',encoding='utf-8-sig'))['packages']:
 if p['id']=='Microsoft.VC.14.44.17.14.CRT.x64.Store.base':
  a=p['payloads'][0];tasks.append(('crtstore',a['url'],a['sha256']))
for row in [('clv','alandtse/CommonLibVR','ng'),('clv2','alandtse/CommonLibVR','master'),('cln','CommonLibSSE-NG/CommonLibSSE-NG','main'),('pugi14','zeux/pugixml','v1.14'),('pugim','zeux/pugixml','master')]:tasks.append(gh(*row))
def raw(v):
 subprocess.run(['curl.exe','-fsSL','https://raw.githubusercontent.com/nlohmann/json/'+v+'/single_include/nlohmann/json.hpp','-o',v+'.hpp'])
with concurrent.futures.ThreadPoolExecutor(8) as t:
 list(t.map(raw,['v3.12.0','v3.11.3']))
 list(t.map(fetch,tasks))
