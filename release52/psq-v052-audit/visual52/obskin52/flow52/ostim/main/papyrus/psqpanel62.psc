Scriptname PSQPanel62 Hidden Native
bool Function EyeList(int ticket, Quest owner, string[] names, string[] labels) global native

bool Function OpenEyes(int ticket, Quest owner) global
    string[] names = JsonUtil.StringListToArray("PSQ/EyeMaterials", "names")
    string[] labels = JsonUtil.StringListToArray("PSQ/EyeMaterials", "displaynames")
    return EyeList(ticket, owner, names, labels)
EndFunction

