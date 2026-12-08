#pragma once

#include "queue.h"

#include <filesystem>
#include <iostream>
#include <mutex>
#include <queue>

namespace globalVars {
extern std::mutex qMutex;
extern std::queue<command> q;
extern std::vector<std::filesystem::directory_entry> path;
extern int sizeOfVector;
extern bool shouldInput;
extern int dirIncrement;
} // namespace globalVars
//
