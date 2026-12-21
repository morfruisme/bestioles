#include "engine.h"



void Engine::Thread::run() {
  init();
  do {
    sem.acquire();
    if (step(_tick++))
      e->quit = true;
  } while (!e->quit);
}



void Engine::run() {    
  clock::time_point prev[MAX_THREADS];
  clock::time_point now = clock::now();
  for (int i = 0; i < sub_count; i++)
    prev[i] = now;

  while (!quit) {
    auto now = clock::now();

    for (int i = 0; i < sub_count; i++) {
      if (now - prev[i] >= dt[i]) {
        sub[i]->tick();
        prev[i] = now;
      }
    }

    clock::time_point next = prev[0] + dt[0];
    for (int i = 1; i < sub_count; i++)
      next = std::min(next, prev[i] + dt[i]);
    std::this_thread::sleep_until(next);
  }

  for (int i = 0; i < sub_count; i++)
    sub[i]->tick();
}

void Engine::start() {
  for (int i = 0; i < sub_count; i++)
    sub[i]->start();
  t = std::thread(&Engine::run, this);
}

Engine::~Engine() {
  t.join();
  for (int i = 0; i < sub_count; i++) {
    sub[i]->join();
    delete sub[i];
  }
}
