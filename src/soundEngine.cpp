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

    while (true) {

      {
        std::lock_guard<std::mutex> lock(globalVars::qMutex);

        if (!globalVars::q.empty()) {

          if (globalVars::q.front() == command::next) {
            globalVars::q.pop();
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
          if (globalVars::q.front() == command::prev) {
            globalVars::q.pop();
            ma_sound_uninit(&sound);

            globalVars::dirIncrement--;
            if (globalVars::dirIncrement == -1) {
              globalVars::shouldInput = false;
              return 0;
            }
            data = globalVars::path[globalVars::dirIncrement];

            break;
          }
          if (globalVars::q.front() == command::toggleState) {
            globalVars::q.pop();
            if (ma_sound_is_playing(&sound)) {
              ma_sound_stop(&sound);
            } else {
              ma_sound_start(&sound);
            }
            continue;
          }
          if (globalVars::q.front() == command::exit) {
            globalVars::q.pop();
            ma_sound_uninit(&sound);
            return 0;
          }
        }
      }

      std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
  }
  return 0;
}
