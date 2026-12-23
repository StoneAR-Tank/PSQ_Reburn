import re,sys
def f(file,n):
 return next(x for x in open(file+'.txt',encoding='utf8').read().split('### ') if x.lower().startswith(n.lower()+' '))
for arg in sys.argv[1:]:
 file,n,*pat=arg.split(':')
 for x in open(file+'.txt',encoding='utf8').read().split('### ')[1:]:
  if re.fullmatch(n,x.split()[0],re.I):
   print(x.splitlines()[0])
   for l in x.splitlines()[1:]:
    if not pat or re.search(pat[0],l,re.I):print(re.sub('::temp','t',l))
