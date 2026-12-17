"""Clean PSC source audit only. Never stages archives."""
from rebuild import compile_scripts,load,deps,out
from routes051 import audit
import json
if __name__=='__main__':
 sources,refs,fom,gaps=compile_scripts()
 complete=load('Complete.json')
 assert len(refs)==225 and {v for k,v in fom.items() if k.lower().endswith('.pex')}==set(refs)
 assert {v for k,v in complete.items() if k.lower().endswith('.pex')}<=set(refs)
 report=audit(fom,complete,deps/'assets',gaps)
 (out/'routes.json').write_text(json.dumps(report,indent=1))
 if gaps:raise SystemExit('Incomplete PSC sources. See out/missing.json. No packages produced.')
