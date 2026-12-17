#pragma once
// One linear-light material for all visible PSQ marks. No region or texture ID here.
struct InkChannel {
    V pigment{.295f,.004f,.073f};
    V emission{1.17f,.048f,.375f};
    V hot{.60f,.95f,.69f};
    float gain=1.f;
    F4 sample(float t) const {
        auto beat=[t](float center,float width){
            const float d=(t-center)/width;
            return exp2f(-2.f*d*d);
        };
        float pulse=.76f*beat(.06f,.237f)+1.45f*beat(.51f,.119f)
                  +.91f*beat(1.29f,.24f)+1.40f*beat(5.91f,.157f)
                  +.93f*beat(6.33f,.177f)+.97f*beat(8.39f,.21f)+1.42f*beat(9.06f,.122f);
        float light=gain*(pulse+.078f+.054f*cosf(5*t));
        V color=pigment+emission*light+hot*max(0.f,light-.99f);
        float through=max(1-smooth(1.02f,1.43f,t),smooth(4.82f,5.24f,t)*(1-smooth(6.36f,6.88f,t))+smooth(7.36f,7.66f,t)*(1-smooth(9.45f,9.89f,t)));
        return {color,through};
    }
};
