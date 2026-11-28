// Copyright 2024-2025 <kamilekmensik@gmail.com>

#include <cstdint>
#include <filesystem>
#include <fstream>

#include <miniaudio.h>

#include "Include/Engine/Assets/SoundAsset.h"
#include "Include/Core.h"
#include "Include/Engine/Assets/AssetFlags.h"
#include "Include/Engine/Utils/PathHelpers.h"

namespace Borek {

namespace fs = std::filesystem;

SoundAsset::~SoundAsset()
{
        Unload();
}

void
SoundAsset::Serialize(const fs::path &path)
{
        std::ofstream asset(path, std::ios::binary);
        const int filepath_size = filepath.size();

        asset.write(RCAST<const char*>(&flags.val), sizeof(uint32_t))
             .write(RCAST<const char*>(&volume), sizeof(float))
             .write(RCAST<const char*>(&filepath_size), sizeof(int))
             .write(filepath.c_str(), filepath.size());
}

void
SoundAsset::Deserialize(const fs::path &path)
{
        std::ifstream asset(path, std::ios::binary);
        int filepath_size = filepath.size();

        asset.read(RCAST<char*>(&flags.val), sizeof(uint32_t))
             .read(RCAST<char*>(&volume), sizeof(float))
             .read(RCAST<char*>(&filepath_size), sizeof(int));

        filepath.resize(filepath_size);
        asset.read(filepath.data(), filepath_size);
}

void
SoundAsset::Load()
{
}

void
SoundAsset::Unload()
{
}

fs::path
SoundAsset::ResolveFilePath() const
{
        fs::path path(filepath);
        if (path.is_absolute())
                return path;

        return Utils::Path::FromRelative(path);
}

uint32_t
SoundAsset::GetMaFlags() const
{
        uint32_t ma_flags = 0;
        if (flags.HasFlags(SoundFlags_Stream))
                ma_flags |= MA_SOUND_FLAG_STREAM;
        if (flags.HasFlags(SoundFlags_Looping))
                ma_flags |= MA_SOUND_FLAG_LOOPING;

        return ma_flags;
}

uint32_t
SoundAsset::GetType() const
{
        return AssetType_Sound;
}


}  // namespace Borek
