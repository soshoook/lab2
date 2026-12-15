#include <iostream>
#include <thread>
#include <vector>
#include <string>
#include "blockingQueue.h"
using namespace std;

void producer(BlockingQueue<string>& queue){
    //тестовые строки - уберу потом
    queue.push("Иванов;Иван;Иванович;+79001112233");
    queue.push("Петров;Пётр;Петрович;+79002223344");
    queue.push("Сидоров;Сидор;Сидорович;+79003334455");
    queue.push("Алексеев;Алексей;Алексеевич;+79004445566");
    queue.close();
    cout << "Producer finished" << endl;
}

void consumer(int id, BlockingQueue<string>& queue){
    string task;
    while (queue.pop(task)) {
        cout << "Consumer " << id << "got: " << task << endl;
    }
    cout << "Consumer " << id << "finished" << endl;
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