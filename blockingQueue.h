#pragma once

#include <queue>
#include <mutex>
#include <condition_variable>
using namespace std;

template <typename T>
class BlockingQueue {
private:
    queue<T> tasks;
    mutex mutex_;
    condition_variable cv;
    bool closed = false;

public:
    void push(T task) { //кладем задачу
        {
            lock_guard<mutex> lock(mutex_);
            if (closed) return;
            tasks.push(move(task));
        }
        cv.notify_one();
    }

    bool pop(T& task) { //забрать задачу
        unique_lock<mutex> lock(mutex_);

        cv.wait(lock, [this] {
            return !tasks.empty() || closed;
        });

        if (tasks.empty())
            return false; //очередь пуста и закрыта - false

        task = move(tasks.front());
        tasks.pop();
        return true; //иначе забирает и true
    }

    void close() { //закрыть очередь
        {
            lock_guard<mutex> lock(mutex_);
            closed = true;
        }
        cv.notify_all();
    }
};