#pragma once

#include <filesystem>

const char s = std::filesystem::path::preferred_separator;
const std::string directory = std::filesystem::current_path().string() + s;