// Copyright 2024-2025 <kamilekmensik@gmail.com>

#pragma once

#include "miniaudio.h"

#include "Include/Core.h"

#include <string>
#include <unordered_map>

namespace Borek {

class SoundEngine {
public:
        static void
        Init();

        static void
        Deinitialize();

        static void
        Play(const std::string& path);

        static ma_result
        CreateSound(const std::string& asset_path, const std::string& file_path,
                    uint32_t flags, float volume, ma_sound* out_sound);

        static ma_engine&
        Get() { return s_Engine; }

        static bool
        IsInitialized() { return s_EngineInitialized; }

        static int
        GetGeneration() { return s_EngineGeneration; };

private:
        static ma_engine s_Engine;
        static bool s_EngineInitialized;
        static int s_EngineGeneration;
        static std::unordered_map<std::string, Uniq<ma_sound>> s_SoundCache;
};

}  // namespace Borek
