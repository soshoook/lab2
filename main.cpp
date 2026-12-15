#include <iostream>
#include <thread>
#include <vector>
#include <string>
#include "blockingQueue.h"
using namespace std;

int main() {
    cout << "program is starting..." << endl;

    BlockingQueue<string> queue;
    cout << "blocking queue created succesfully" << endl;
    cout << "program is finished." << endl;
    return 0;
}