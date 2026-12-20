#pragma once

#include <chrono>
#include <thread>
#include <semaphore>

#define WIDTH 400
#define HEIGHT 300
#define FPS 60

#define PHYSICS_RATE 240
#define RENDER_RATE FPS

#define MAX_THREADS 10



extern bool quit;

class ClockThread {
  using clock = std::chrono::steady_clock;

  std::thread t;
  
  int sub_count = 0;
  std::binary_semaphore* sem[MAX_THREADS];
  clock::duration dt[MAX_THREADS];
  
  void run() {
    clock::time_point prev[MAX_THREADS];
    auto now = clock::now();
    for (int i = 0; i < MAX_THREADS; i++)
      prev[i] = now;

    while (!quit) {
      auto now = clock::now();

      for (int i = 0; i < sub_count; i++) {
        if (now - prev[i] >= dt[i]) {
          sem[i]->try_acquire();
          sem[i]->release();
          prev[i] = now;
        }
      }

      auto next = prev[0] + dt[0];
      for (int i = 1; i < sub_count; i++)
        next = std::min(next, prev[i] + dt[i]);
      std::this_thread::sleep_until(next);
    }
  }

public:
  ~ClockThread() { t.join(); }
  
  template <uint32_t rate>
  void subscribe(std::binary_semaphore* sem) {
    if (sub_count < MAX_THREADS) {
      this->sem[sub_count] = sem;
      dt[sub_count] = std::chrono::duration_cast<clock::duration>(
        std::chrono::duration<uint32_t, std::ratio<1, rate>>(1));
      sub_count++;
    }
  }

  void start() { t = std::thread(&ClockThread::run, this); }
};

template<uint32_t rate>
class FixedRateThread {
protected:
  std::binary_semaphore sem{0};
  // static constexpr uint32_t rate = _rate;

  FixedRateThread(ClockThread& c) { c.subscribe<rate>(&sem); }
  virtual void run() = 0;

public:
  void start() { std::thread(&FixedRateThread::run, this).detach(); }
};
