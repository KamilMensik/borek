// Copyright 2024-2025 <kamilekmensik@gmail.com>

#include "Include/Components/SoundplayerComponent.h"
#include "Include/Base/MsgConnection.h"
#include "Include/Base/Sound.h"
#include "Include/Debug/Log.h"
#include "Include/Engine/Alloc.h"

#include <filesystem>
#include <string>

namespace Borek {

namespace {

void
UninitSound(Uniq<ma_sound>& sound)
{
        if (!sound)
                return;

        ma_sound_uninit(sound.get());
        sound.reset();
}

}

SoundPlayerComponent::SoundPlayerComponent()
{
        on_finished = NewAUniq<MsgConnection>();
}

SoundPlayerComponent::~SoundPlayerComponent()
{
        if (flags.HasFlags(SoundPlayerFlags_Playing))
                Stop();

        UninitSound(sound);
}

SoundPlayerComponent::SoundPlayerComponent(const SoundPlayerComponent& other)
{
        flags = other.flags;
        flags.SetFlags(SoundPlayerFlags_Playing, false);
        asset = other.asset;
        on_finished = NewAUniq<MsgConnection>();
        *on_finished = *other.on_finished;
}

SoundPlayerComponent::SoundPlayerComponent(SoundPlayerComponent&& other)
{
        flags = other.flags;
        asset = std::move(other.asset);
        sound = std::move(other.sound);
        on_finished = std::move(other.on_finished);
        other.flags.SetFlags(SoundPlayerFlags_Playing, false);
}

SoundPlayerComponent&
SoundPlayerComponent::operator =(const SoundPlayerComponent& other)
{
        if (this == &other)
                return *this;

        UninitSound(sound);
        flags = other.flags;
        flags.SetFlags(SoundPlayerFlags_Playing, false);
        asset = other.asset;
        on_finished = NewAUniq<MsgConnection>();
        *on_finished = *other.on_finished;
        return *this;
}

SoundPlayerComponent&
SoundPlayerComponent::operator =(SoundPlayerComponent&& other)
{
        if (this == &other)
                return *this;

        UninitSound(sound);
        flags = other.flags;
        sound = std::move(other.sound);
        asset = std::move(other.asset);
        on_finished = std::move(other.on_finished);
        other.flags.SetFlags(SoundPlayerFlags_Playing, false);
        return *this;
}

void
SoundPlayerComponent::Play()
{
        if (!asset.IsValid() || !SoundEngine::IsInitialized())
                return;

        if (!sound) {
                std::string path = asset->ResolveFilePath().string();
                sound = NewUniq<ma_sound>();

                ma_result result = SoundEngine::CreateSound(asset->filepath,
                                                            path,
                                                            asset->GetMaFlags(),
                                                            asset->volume,
                                                            sound.get());
                if (result != MA_SUCCESS) {
                        BOREK_ENGINE_ERROR("Failed to load sound '{}' from '{}' (miniaudio error {})",
                                           asset->filepath, path, (int)result);
                        sound.reset();
                        return;
                }
        }

        ma_result result = ma_sound_seek_to_second(sound.get(), 0.0f);
        if (result != MA_SUCCESS) {
                BOREK_ENGINE_ERROR("Failed to rewind sound '{}' (miniaudio error {})",
                                   asset->filepath, (int)result);
                return;
        }

        result = ma_sound_start(sound.get());
        if (result != MA_SUCCESS) {
                BOREK_ENGINE_ERROR("Failed to play sound '{}' (miniaudio error {})",
                                   asset->filepath, (int)result);
                return;
        }

        flags.SetFlags(SoundPlayerFlags_Playing, true);
}

void
SoundPlayerComponent::Stop()
{
        if (!sound || !(flags & SoundPlayerFlags_Playing))
                return;

        flags.SetFlags(SoundPlayerFlags_Playing, false);
        ma_sound_stop(sound.get());
}

void
SoundPlayerComponent::Switch(const Asset<SoundAsset> asset)
{
        Stop();
        UninitSound(sound);
        this->asset = asset;
}

bool
SoundPlayerComponent::Finished()
{
        if (!sound || !(flags & SoundPlayerFlags_Playing && ma_sound_at_end(sound.get())))
                return false;
        
        flags.SetFlags(SoundPlayerFlags_Playing, false);
        return true;
}

}  // namespace Borek
