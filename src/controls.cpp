#include "controls.h"
#include "sharedToAll.h"

#include <chrono>
#include <iostream>
#include <istream>
#include <thread>

std::istream &operator>>(std::istream &in, command &c) {
  std::string word;
  in >> word;
  if (word == "next")
    c = command::next;
  else if (word == "prev")
    c = command::prev;
  else if (word == "toggle")
    c = command::toggleState;
  else if (word == "shuffle")
    c = command::shuffle;
  else if (word == "exit")
    c = command::exit;
  else
    in.setstate(std::ios::failbit);
  return in;
}

void Choice() {

  command c;
  while (c != command::exit) {

    if (!globalVars::shouldInput) { // defined in sound engine
      return;
    }
    std::cout << R"(
    next - move forward by 1
    prev - move backward by 1
    toggle - toggle pause|play
    shuffle - shuffle
    exit - exit
    :: )";
    std::cin >> c;
    std::cin.clear();

    switch (c) {

    case command::next: {
      std::lock_guard<std::mutex> lock(globalVars::qMutex);
      globalVars::q.push(c);
    } break;
    case command::prev: {
      std::lock_guard<std::mutex> lock(globalVars::qMutex);
      globalVars::q.push(c);
    } break;
    case command::toggleState: {
      std::lock_guard<std::mutex> lock(globalVars::qMutex);
      globalVars::q.push(c);
    } break;
    case command::shuffle: {
      std::lock_guard<std::mutex> lock(globalVars::qMutex);
      globalVars::q.push(c);
    } break;
    case command::exit: {
      std::lock_guard<std::mutex> lock(globalVars::qMutex);
      globalVars::q.push(c);
    } break;
    default:

      std::cout << "INVALID";
    }
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
  }
}
