#pragma once
#include "common.hpp"
#include "memory/bus.hpp"
#include <filesystem>
#include <vector>
namespace wii { struct LoadResult{u32 entry=0;unsigned text_sections=0,data_sections=0;u64 loaded_bytes=0;}; std::vector<u8> read_binary(const std::filesystem::path&); LoadResult load_dol(Bus&,std::span<const u8>); LoadResult load_elf(Bus&,std::span<const u8>); LoadResult load_executable(Bus&,const std::filesystem::path&); }
