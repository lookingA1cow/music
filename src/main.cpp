#include "controls.h"
#include "sharedToAll.h"
#include "soundEngine.h"

#include <algorithm>
#include <filesystem>
#include <iostream>
#include <mutex>
#include <queue>
#include <thread>

std::mutex globalVars::qMutex;
std::queue<command> globalVars::q;
std::vector<std::filesystem::directory_entry> globalVars::path;
int globalVars::sizeOfVector;
int globalVars::dirIncrement;
bool globalVars::shouldInput = true;
std::vector<int> idx;

int main() {

  std::string Dir = "/home/joy/projects/wait/some/songs/";

  std::filesystem::path music{Dir};
  std::filesystem::path file = music.parent_path().filename();

  for (const auto &data :
       std::filesystem::directory_iterator(file)) { // contains all file paths
    globalVars::path.push_back(data);
  }
  std::sort(globalVars::path.begin(), globalVars::path.end());
  globalVars::sizeOfVector = globalVars::path.size();

  // std::cout << globalVars::sizeOfVector;
  for (int i = 0; i < globalVars::sizeOfVector; ++i)
    idx.push_back(i);

  globalVars::dirIncrement = 0;

  ma_engine engine; // creates the engine var

  if (ma_engine_init(nullptr, &engine) != MA_SUCCESS) {
    std::cerr << "Audio device failed\n";
    return 1;
  }

  std::thread t1(Choice);

  TheEngine(&engine, file);

  std::cout << "\nexiting engine";

  ma_engine_uninit(&engine);

  t1.join();

  return 0;
}
