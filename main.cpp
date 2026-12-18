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
#include <mutex>
mutex coutMutex;

struct ConsumerResult {
    map<string, vector<string>> groups; 
};

void producer(BlockingQueue<string>& queue, const string& path) {
    ifstream file(path);
    if (!file.is_open()) {
        cout << "failed to open file: " << path << endl;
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

    {
        lock_guard<mutex> lk(coutMutex);
        cout << "producer finished reading file" << endl;
    }
}

void consumer(int id, BlockingQueue<string>& queue, ConsumerResult& result) {
    string task;
    while (queue.pop(task)) {
        {
            lock_guard<mutex> lk(coutMutex);
            cout << "consumer " << id << " got: " << task << endl;
        }

        stringstream ss(task);
        string lastName, firstName, patronymic, phone;
        getline(ss, lastName, ';');
        getline(ss, firstName, ';');
        getline(ss, patronymic, ';');
        getline(ss, phone);
        if (lastName.empty()) {
            continue;
        }
        char firstLetter = static_cast<char>(toupper(static_cast<unsigned char>(lastName[0])));
        // обработка телефона
        string digits;
        for (char c : phone) {
            if (isdigit(static_cast<unsigned char>(c))) {
                digits += c;
            }
        }

        if (digits.size() == 11 && digits[0] == '8') {
            digits[0] = '7';
        }

        string operatorCode = "INVALID";
        if (digits.size() == 11 && digits[0] == '7') {
            operatorCode = digits.substr(1, 3);   // код оператора
        }
        // итоговая группа
        string group = string(1, firstLetter) + "-" + operatorCode;

        this_thread::sleep_for(chrono::milliseconds(150)); // имитация нагрузки

        result.groups[group].push_back(task);
    }

    {
        lock_guard<mutex> lk(coutMutex);
        cout << "consumer " << id << " finished" << endl;
    }
}

int main(int argc, char* argv[]) {
    cout << "program is starting..." << endl;

    string path = (argc > 1) ? argv[1] : "contacts.txt";
    BlockingQueue<string> queue;
    cout << "blocking queue created succesfully\n" << endl;

    thread prod(producer, ref(queue), path); //producer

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

   map<string, vector<string>> fGroups;
    for (const auto& res : results) {
        for (const auto& [group, contacts] : res.groups) {
            auto& dest = fGroups[group];
            dest.insert(dest.end(), contacts.begin(), contacts.end());
        }
    }

    cout << "\n=== grouping results ===\n";

    for (const auto& [group, contacts] : fGroups) {
        cout << "\n" << group << " (" << contacts.size() << " contacts):" << endl;
        
        for (const auto& contact : contacts) {
            cout << "  - " << contact << endl;
        }
    }
    
    cout << "program is finished." << endl;
    return 0;
}