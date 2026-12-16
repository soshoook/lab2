#include <iostream>
#include <thread>
#include <vector>
#include <string>
#include <fstream>
#include "blockingQueue.h"
using namespace std;

void producer(BlockingQueue<string>& queue){
    ifstream file("contacts.txt");
    if (!file.is_open()){
        cout << "failed to open file contacts.txt" << endl;
        queue.close();
        return;
    }

    string line;
    while (getline(file, line)){
        if (!line.empty()){
            queue.push(line);
        }
    }

    queue.close();
    cout << "producer finished reading file" << endl;
}

void consumer(int id, BlockingQueue<string>& queue){
    string task;
    while (queue.pop(task)) {
        cout << "consumer " << id << " got: " << task << endl;
    }
    cout << "consumer " << id << " finished" << endl;
}

int main() {
    cout << "program is starting..." << endl;

    BlockingQueue<string> queue;
    cout << "blocking queue created succesfully" << endl;

    thread prod(producer, ref(queue)); //producer

    vector<thread> consumers; //3 consumers
    for (int i = 1; i <= 3; i++){
        consumers.emplace_back(consumer, i, ref(queue));
    }

    prod.join();
    for (auto& t : consumers) {
        t.join();
    }
    
    cout << "program is finished." << endl;
    return 0;
}