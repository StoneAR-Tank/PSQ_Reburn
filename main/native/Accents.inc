// Private PSQ descriptors only. A missing menu pack never blocks its owner.
namespace psqAudio {
constexpr const char* samples[]={
    "open","focus","accept","back","flip","tab","close",
    "inscribe","distill","ascend","souls"
};
static void play(RE::FormID cue,float gain,bool vary=false){
    if(cue<0x800 || cue>=0x800+std::size(samples) || !std::isfinite(gain) || gain<=0.f)return;
    if(auto* tasks=SKSE::GetTaskInterface())tasks->AddTask([cue,gain,vary]{
        auto* data=RE::TESDataHandler::GetSingleton();
        auto* audio=RE::BSAudioManager::GetSingleton();
        if(!data||!audio)return;
        auto* sound=data->LookupForm<RE::BGSSoundDescriptorForm>(0xF000u + (cue - 0x800u),"PSQ PlayerSuccubusQuest.esm");
        auto i=cue-0x800;
        if(!sound||!external33::InstalledResource((std::string("Data/sound/fx/psq/velvet/")+samples[i]+".wav").c_str())){
            static std::array<bool,std::size(samples)> warned{};
            if(!std::exchange(warned[i],true))
                SKSE::log::warn("[PSQ-UI] Missing PSQ core menu sound record or WAV, muted {}",samples[i]);
            return;
        }
        RE::BSSoundHandle h;
        if(!audio->GetSoundHandle(h,sound))return;
        if(vary){
            static std::array<unsigned,std::size(samples)> cycle{};
            constexpr float pitch[]{1.f,.989f,1.013f,.996f};
            h.SetFrequency(pitch[(cycle[i]++)%std::size(pitch)]);
        }
        h.SetVolume(std::clamp(gain,0.f,1.f));
        h.Play();
    });
}
static void accent(RE::FormID cue){
    const auto options=scarlet::get();
    if(options.audio&&options.volume)play(cue,options.volume*.01f);
}
}
