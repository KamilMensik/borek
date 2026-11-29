// Copyright 2024-2025 <kamilekmensik@gmail.com>

#include "Include/Base/Sound.h"
#include "Include/Debug/Log.h"
#include "Include/Engine/Assets/SoundAsset.h"
#include "miniaudio.h"

namespace Borek {

void
SoundEngine::Init()
{
        ma_result result;
        result = ma_engine_init(NULL, &s_Engine);
        if (result != MA_SUCCESS) {
                BOREK_ENGINE_ERROR("Failed to initialize sound engine, code: {}",
                                   (int)result);
                return;
        }

        BOREK_ENGINE_INFO("INITIALIZED SOUND ENGINE");
        s_EngineInitialized = true;
        s_EngineGeneration++;
}

void
SoundEngine::Deinitialize()
{
        if (!s_EngineInitialized)
                return;

        for (auto& [path, sound] : s_SoundCache) {
                if (sound)
                        ma_sound_uninit(sound.get());
        }
        s_SoundCache.clear();

        ma_engine_uninit(&s_Engine);
        s_EngineInitialized = false;
}

void
SoundEngine::Play(const std::string& path)
{
        BOREK_ENGINE_INFO("Played sound, got result: {}", (int)ma_engine_play_sound(&s_Engine, path.c_str(), NULL));
}

ma_result
SoundEngine::CreateSound(const std::string& asset_path,
                         const std::string& file_path,
                         uint32_t flags,
                         float volume,
                         ma_sound* out_sound)
{
        if (!s_EngineInitialized || out_sound == nullptr)
                return MA_INVALID_ARGS;

        if (flags & MA_SOUND_FLAG_STREAM) {
                ma_result result = ma_sound_init_from_file(&s_Engine,
                                                           file_path.c_str(),
                                                           flags,
                                                           NULL, NULL,
                                                           out_sound);
                if (result == MA_SUCCESS) {
                        ma_sound_set_volume(out_sound, volume);
                        BOREK_ENGINE_INFO("Loaded sound '{}' from '{}'",
                                          asset_path, file_path);
                }
                return result;
        }

        auto cached = s_SoundCache.find(file_path);
        if (cached == s_SoundCache.end()) {
                Uniq<ma_sound> source = NewUniq<ma_sound>();
                ma_result result = ma_sound_init_from_file(&s_Engine,
                                                           file_path.c_str(),
                                                           flags | MA_SOUND_FLAG_NO_DEFAULT_ATTACHMENT,
                                                           NULL, NULL,
                                                           source.get());
                if (result != MA_SUCCESS)
                        return result;

                BOREK_ENGINE_INFO("Loaded sound '{}' from '{}'",
                                  asset_path, file_path);
                cached = s_SoundCache.emplace(file_path, std::move(source)).first;
        }

        ma_result result = ma_sound_init_copy(&s_Engine,
                                              cached->second.get(),
                                              flags,
                                              NULL,
                                              out_sound);
        if (result == MA_SUCCESS)
                ma_sound_set_volume(out_sound, volume);
        return result;
}

ma_engine SoundEngine::s_Engine;
bool SoundEngine::s_EngineInitialized = false;
int SoundEngine::s_EngineGeneration = 0;
std::unordered_map<std::string, Uniq<ma_sound>> SoundEngine::s_SoundCache;


}  // namespace Borek
