// This action runs after the panel and its style layer have installed present.
var psqProfiledPresent = _root.present;
_root.presentMs = -1;
_root.presentClips = -1;
_root.present = function(ops, focus, page, aspect, roles) {
    var start;
    if (!_root.psqProfileClips) {
        start = getTimer();
        try {
            return psqProfiledPresent(ops, focus, page, aspect, roles);
        } finally {
            _root.presentMs = getTimer() - start;
        }
    }

    var prototype = MovieClip.prototype;
    var createClip = prototype.createEmptyMovieClip;
    var attachClip = prototype.attachMovie;
    var created = 0;
    prototype.createEmptyMovieClip = function(name, depth) {
        var item = createClip.call(this, name, depth);
        if (item != undefined) {
            ++created;
        }
        return item;
    };
    prototype.attachMovie = function(symbol, name, depth, initial) {
        var item = arguments.length == 3 ?
            attachClip.call(this, symbol, name, depth) :
            attachClip.call(this, symbol, name, depth, initial);
        if (item != undefined) {
            ++created;
        }
        return item;
    };
    start = getTimer();
    try {
        return psqProfiledPresent(ops, focus, page, aspect, roles);
    } finally {
        _root.presentMs = getTimer() - start;
        _root.presentClips = created;
        prototype.createEmptyMovieClip = createClip;
        prototype.attachMovie = attachClip;
    }
};
