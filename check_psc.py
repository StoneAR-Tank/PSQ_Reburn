from compile_psc import compile_scripts,load
sources,refs,ids,gaps=compile_scripts()
assert len(refs)==len(sources)==len(ids)==225 and not gaps
assert set(refs)==set(ids.values()) and set(load('recipe.json')['manualScriptIds'].values())<=set(refs)
print('PASS: every PSQ direct-source VM contract, FOMOD and Complete')
