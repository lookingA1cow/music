#include "soundEngine.h"
#include "controls.h"
#include "miniaudio.h"
#include "sharedToAll.h"

#include <filesystem>
#include <iostream>
#include <thread>
#include <vector>

int TheEngine(ma_engine *engine, std::filesystem::path &files) {

  ma_sound sound; // checks for file compatibility

  bool beginning = true;

  std::filesystem::directory_entry data;

  while (true) {
    if (beginning) {
      data = globalVars::path[0];
    }
    beginning = false;

    ma_result result =
        ma_sound_init_from_file(engine, data.path().c_str(),
                                MA_SOUND_FLAG_STREAM, nullptr, nullptr, &sound);

    if (result != MA_SUCCESS) {
      std::cerr << "Decode failed: " << ma_result_description(result) << "\n";
      ma_engine_uninit(engine);
      return 1;
    }

    ma_sound_start(&sound); // starts the song

    bool state = true;
    while (state) {

      {
        std::lock_guard<std::mutex> lock(globalVars::qMutex);

        if (!globalVars::q.empty()) {

          if (globalVars::q.front() == command::next) {
            globalVars::q.pop();
            state = false;
            ma_sound_uninit(&sound);
            globalVars::dirIncrement++;

            if (globalVars::dirIncrement ==
                globalVars::sizeOfVector) {    // exits sound engine
              globalVars::shouldInput = false; // HERE LOOK HERE
              return 0;
            }

            data = globalVars::path[globalVars::dirIncrement];

            break;
          }
          // if (q.front() == command::prev) {
          //   // q.pop();
          //   for (const auto &data : chunkOFTen)
          //     std::cout << data << " ";
          // }
        }
      }

      std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
  }
  return 0;
}
