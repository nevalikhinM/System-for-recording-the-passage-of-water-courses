#pragma once

#include "school.hpp"

#include <filesystem>

DrivingSchool loadSchool(const std::filesystem::path& path);
void saveSchool(const DrivingSchool& school, const std::filesystem::path& path);
