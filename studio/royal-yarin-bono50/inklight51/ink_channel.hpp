#pragma once
struct InkChannel {
    float satiety=1.f;
    float seconds=-1;
    F4 sample(float t) const {
        auto beat=[t](float center,float width){
            float d=(t-center)/width;
            return exp2f(-2*d*d);
        };
        // Cloth projection is fully gone on the last frame of entry.
        float active=1-smooth(6.02f,6.20f,t)+smooth(7.4f,7.51f,t);
        float pulse=.50f*beat(.06f,.237f)+beat(.51f,.119f)+.56f*beat(1.29f,.24f)
                  +beat(5.91f,.157f)+.55f*beat(8.39f,.21f)+beat(9.06f,.122f);
        return {seconds<0?t:seconds,clamp(satiety,0.f,1.f),pulse,active};
    }
};
