#include <iostream>
#include <thread>
#include <vector>
#include <string>
#include <fstream>
#include <map>
#include <cctype>
#include <sstream>
#include "blockingQueue.h"
using namespace std;

struct ConsumerResult {
    map<char, std::vector<std::string>> groups;
};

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

void consumer(int id, BlockingQueue<string>& queue, ConsumerResult& result){
    string task;
    while (queue.pop(task)) {
        cout << "consumer " << id << " got: " << task << endl;
        stringstream ss(task); // парсим строку
        string lastName, firstName, patronymic, phone;

        if (!getline(ss, lastName, ';')) continue;
        if (!getline(ss, firstName, ';')) continue;
        if (!getline(ss, patronymic, ';')) continue;
        if (!getline(ss, phone, ';')) continue;
        if (lastName.empty()) continue;

        char firstLetter = static_cast<char>(toupper(static_cast<unsigned char>(lastName[0]))); // первая буква имени
        result.groups[firstLetter].push_back(task); 
    }
    cout << "consumer " << id << " finished" << endl;
}

int main() {
    cout << "program is starting..." << endl;

    BlockingQueue<string> queue;
    cout << "blocking queue created succesfully" << endl;

    thread prod(producer, ref(queue)); //producer

    const int num_consumers = 3; //3 consumers
    vector<ConsumerResult> results(num_consumers);
    vector<thread> consumers;

    for (int i = 0; i < num_consumers; ++i) {
        consumers.emplace_back(consumer, i + 1, ref(queue), ref(results[i]));
    }

    prod.join();
    for (auto& t : consumers) {
        t.join();
    }

    map<char, vector<string>> fGroups; // объединение всех consumer
    for (const auto& res : results) {
        for (const auto& [letter, contacts] : res.groups) {
            auto& dest = fGroups[letter];
            dest.insert(dest.end(), contacts.begin(), contacts.end());
        }
    }

    cout << "\n=== grouping results ===\n";
    for (const auto& [letter, contacts] : fGroups) {
        cout << letter << ": " << contacts.size() << " contacts\n";
    }
    
    cout << "program is finished." << endl;
    return 0;
}