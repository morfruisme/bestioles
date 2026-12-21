#pragma once

#include <functional>
#include <atomic>
#include <thread>
#include <semaphore>
#include <chrono>

#define MAX_THREADS 10



class Engine {
public:
  class Thread {
    Engine* e;
    std::thread t;
    std::function<void()> init;
    std::function<bool(int32_t)> step;
    std::binary_semaphore sem{0};

    int32_t _tick = 0;
    void run();
    
    public:
      Thread(Engine* e, std::function<void()> init, std::function<bool(int32_t tick)> step)
      : e(e), init(init), step(step) {}
      void start() { t = std::thread(&Thread::run, this); }
      void tick() { sem.try_acquire(); sem.release(); }
      void join() { if (t.joinable()) t.join(); }
  };



private:
  std::atomic<bool> quit = false;
  std::thread t;

  using clock = std::chrono::steady_clock;
  int sub_count = 0;
  Thread* sub[MAX_THREADS];
  clock::duration dt[MAX_THREADS];

  void run();
  
public:
  template <uint32_t rate>
  void subscribe(std::function<void()> init, std::function<bool(int32_t tick)> step);
  void start();
  ~Engine();
};



template <uint32_t rate>
void Engine::subscribe(std::function<void()> init, std::function<bool(int32_t tick)> step) {
  if (sub_count < MAX_THREADS) {
  sub[sub_count] = new Thread(this, init, step);
    dt[sub_count] = std::chrono::duration_cast<clock::duration>(
      std::chrono::duration<uint32_t, std::ratio<1, rate>>(1));
    sub_count++;
  }
}
