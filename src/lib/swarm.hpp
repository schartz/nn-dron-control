#pragma once

#include <atomic>
#include <condition_variable>
#include <cstdint>
#include <functional>
#include <list>
#include <memory>
#include <mutex>
#include <thread>
namespace swarm {
class Swarm;
class ExecutionGroup;
using WorkerFunction = std::function<void(uint32_t, uint32_t)>;

class Worker {
public:
  Worker(Swarm *swarm);
  void createThread();
  void lockReady();
  void lockDone();
  void unlockReady();
  void unlockDone();

  void setJob(uint32_t id, ExecutionGroup *group);
  void stop();
  void join();

private:
  bool bIsRunning;
  uint32_t _id;
  uint32_t _group_size;

  Swarm *_swarm;
  ExecutionGroup *_group;
  std::thread _thread;
  WorkerFunction _job;

  std::mutex _ready_mutex;
  std::mutex _done_mutex;

  void run();
  void waitReady();
  void waitDone();
};

class Synchronizer {
public:
  static void lockAtReady(std::list<Worker *> &workers) {
    for (Worker *singleWorker : workers) {
      singleWorker->lockReady();
    }
  }

  static void unlockAtReady(std::list<Worker *> &workers) {
    for (Worker *singleWorker : workers) {
      singleWorker->unlockReady();
    }
  }

  static void lockAtDone(std::list<Worker *> &workers) {
    for (Worker *singleWorker : workers) {
      singleWorker->lockDone();
    }
  }

  static void unlockAtDone(std::list<Worker *> &workers) {
    for (Worker *singleWorker : workers) {
      singleWorker->unlockDone();
    }
  }

  static void stop(std::list<Worker *> &workers) {
    for (Worker *singleWorker : workers) {
      singleWorker->stop();
    }
  }
  static void join(std::list<Worker *> &workers) {
    for (Worker *singleWorker : workers) {
      singleWorker->join();
    }
  }
};

class ExecutionGroup {

private:
  friend Worker;
  const uint32_t _group_size;
  const WorkerFunction _job;
  std::list<Worker *> _workers;

  std::atomic<uint32_t> _done_count;
  std::condition_variable _condition;
  std::mutex _condition_mutex;

  void notifyWorkerDone() {
    {
      std::lock_guard<std::mutex> lg(_condition_mutex);
      ++_done_count;
    }

    _condition.notify_one();
  }

  void waitWorkersDone() {
    std::unique_lock<std::mutex> ul(_condition_mutex);
    _condition.wait(ul, [this] { return _done_count == _group_size; });
  }

  void retrieveWorkers(std::list<Worker *> &available_workers) {
    for (uint32_t i(_group_size); i--;) {
      Worker *worker = available_workers.front();
      available_workers.pop_front();
      worker->setJob(i, this);
      _workers.push_back(worker);
    }
  }

public:
  void start() {
    _done_count = 0U;
    Synchronizer::lockAtDone(_workers);
    Synchronizer::unlockAtReady(_workers);
  }

  void waitExecutionDone() {
    waitWorkersDone();
    Synchronizer::lockAtReady(_workers);
    Synchronizer::unlockAtDone(_workers);
    _workers.clear();
  }

  ExecutionGroup(WorkerFunction job, uint32_t group_size, std::list<Worker *> &available_workers)
      : _job(job), _group_size(group_size), _done_count(0U), _condition(), _condition_mutex() {
    retrieveWorkers(available_workers);
    start();
  }

  ~ExecutionGroup() {}
};

class WorkGroup {
private:
  std::shared_ptr<ExecutionGroup> _group;

public:
  WorkGroup() : _group(nullptr) {}
  WorkGroup(std::shared_ptr<ExecutionGroup> execution_group) : _group(execution_group) {}
  void waitExecutionDone() {
    if (_group) {
      _group->waitExecutionDone();
    }
  }
};

class Swarm {
private:
  const uint32_t _thread_count;
  std::atomic<uint32_t> _ready_count;
  std::list<Worker *> _workers;
  std::list<Worker *> _available_workers;
  std::mutex _mutex;

  void createWorker() {
    Worker *new_worker = new Worker(this);
    new_worker->createThread();
    _workers.push_back(new_worker);
  }

  void deleteWorkers() {
    for (Worker *_m : _workers) {
      delete _m;
    }
  }

  void notifyWorkerReady(Worker *worker) {
    std::lock_guard<std::mutex> lg(_mutex);
    ++_ready_count;
    _available_workers.push_back(worker);
  }

  friend Worker;

public:
  Swarm(uint32_t thread_count) : _thread_count(thread_count), _ready_count(0U) {
    for (uint32_t i(thread_count); i--;) {
      createWorker();
    }

    while (_ready_count < _thread_count) {
    }
  }

  ~Swarm() {
    Synchronizer::stop(_workers);
    Synchronizer::unlockAtReady(_workers);
    Synchronizer::join(_workers);
    deleteWorkers();
  }

  WorkGroup execute(WorkerFunction job, uint32_t group_size = 0) {
    if (!group_size) {
      group_size = _thread_count;
    }

    if (group_size > _available_workers.size()) {
      return WorkGroup();
    }

    return WorkGroup(std::make_unique<ExecutionGroup>(job, group_size, _available_workers));
  }
};

Worker::Worker(Swarm *swarm)
    : _swarm(swarm), _group(nullptr), _id(0), _group_size(0), bIsRunning(true), _ready_mutex(), _done_mutex() {}
void Worker::createThread() {
  lockReady();
  _thread = std::thread(&Worker::run, this);
}

void Worker::run() {
  while (true) {
    waitReady();
    if (!bIsRunning) {
      break;
    }

    _job(_id, _group_size);
    waitDone();
  }
}

void Worker::lockReady() { _ready_mutex.lock(); }

void Worker::unlockReady() { _ready_mutex.unlock(); }

void Worker::lockDone() { _done_mutex.lock(); }

void Worker::unlockDone() { _done_mutex.unlock(); }

void Worker::stop() { bIsRunning = false; }

void Worker::join() { _thread.join(); }

void Worker::setJob(uint32_t id, ExecutionGroup *group) {
  _id = id;
  _job = group->_job;
  _group_size = group->_group_size;
  _group = group;
}

void Worker::waitReady() {
  _swarm->notifyWorkerReady(this);
  lockReady();
  unlockReady();
}

void Worker::waitDone() {
  _group->notifyWorkerDone();
  lockDone();
  unlockDone();
}

}; // namespace swarm
