"""Compose the viewport argument with the menu's other API 51 changes."""

def apply_movie(source):
    def replace_once(before, after):
        nonlocal source
        assert source.count(before) == 1, before
        source = source.replace(before, after)
    replace_once('ScaleModeType::kShowAll,1.f', 'ScaleModeType::kExactFit,1.f')
    replace_once('Value args[3];uiMovie->CreateArray(&args[0]);',
                 '''RE::GViewport viewport;
        uiMovie->GetViewport(&viewport);
        Value args[4];args[3]=Value(viewport.width>0 && viewport.height>0 ?
            static_cast<double>(viewport.width)/viewport.height : 1280.0/720.0);
        uiMovie->CreateArray(&args[0]);''')
    replace_once('"_root.present",nullptr,args,3', '"_root.present",nullptr,args,4')
    return source
