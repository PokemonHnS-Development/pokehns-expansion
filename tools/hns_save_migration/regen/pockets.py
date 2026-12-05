"""Write ../data/pockets_v2.json: the bag pocket of each item in a pokehns-expansion checkout (v2/)."""
import json, re
t = open('v2/src/data/items.h').read()
pk = {}
for m in re.finditer(r'\[(ITEM_[A-Z0-9_]+)\]\s*=\s*\{(.*?)\n    \},', t, re.S):
    p = re.search(r'\.pocket\s*=\s*(POCKET_[A-Z_]+)', m.group(2))
    pk[m.group(1)] = p.group(1) if p else None
json.dump(pk, open('../data/pockets_v2.json', 'w'))
print(len(pk), 'items')
