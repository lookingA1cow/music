#pragma once
#include "miniaudio.h"
#include <filesystem>

int TheEngine(ma_engine *engine, std::filesystem::path &path);
