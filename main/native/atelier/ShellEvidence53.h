#pragma once
namespace psq::atelier {
struct ShellEvidence53 {
    bool highPoly, visible, distinct, ordinaryName, skinShader, skinTexture, protectedPart;
    constexpr bool hide() const {
        return highPoly && visible && distinct && ordinaryName && skinShader && skinTexture && !protectedPart;
    }
};
}
