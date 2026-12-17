"""Collect fixture op lists (captured from earlier native builds) into one views.json."""
import json
from pathlib import Path
W = Path(__file__).resolve().parent
r04 = json.loads((W.parent / 'release04/views.json').read_text('utf8'))
tv = json.loads((W.parent / 'transform-v04/views.json').read_text('utf8'))
prof = json.loads((W.parent / 'panel-refit046/profile-views.json').read_text('utf8'))
tabs = []
for i, (label, ident) in enumerate(zip(["成长概览", "变身设置", "吸取设置", "眷属信息", "其他设置"], [90, 91, 93, 94, 95])):
    tabs += ["tab", 309 + 152 * i, 21, 145, 43, ident, label, "active" if i == 1 else ""]
purchase = r04['home'] + [
    "purchaseSheet", 418, 163, 444, 394, -1, "1", "",
    "head", 490, 183, 345, 42, -1, "强化生命上限", "",
    "row", 470, 300, 340, 26, -1, "消耗魅魔能量", "500",
    "row", 470, 336, 340, 26, -1, "强化后剩余", "7864",
    "button", 470, 505, 160, 38, 74, "取消", "",
    "button", 650, 505, 160, 38, 73, "确认强化", ""]
views = {
    # name: [page, ops, focus]
    'home': [0, r04['home'], 84],
    'spell': [5, r04['1'], 86],
    'known': [5, r04['known'], -1],
    'purchase': [0, purchase, 73],
    'drain': [4, prof['drain'][1], 11],
    'part': [6, tv['part'] + tabs, -1],
    'slider': [6, tv['slider'] + tabs, -1],
}
(W / 'views.json').write_text(json.dumps(views, ensure_ascii=False), 'utf8')
print({k: len(v[1]) // 8 for k, v in views.items()})
