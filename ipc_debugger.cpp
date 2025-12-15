#include <iostream>
#include <queue>
#include <stack>
#include <string>

using namespace std;

queue<string> ipcQueue;
stack<string> debugStack;

void sendMessage() {
    string msg;
    cout << "Enter message: ";
    cin.ignore();
    getline(cin, msg);
    ipcQueue.push(msg);
    debugStack.push("Sent: " + msg);
    cout << "Message Sent\n";
}

void receiveMessage() {
    if (ipcQueue.empty()) {
        debugStack.push("Error: Receive on empty queue");
        cout << "Deadlock Detected\n";
        return;
    }
    string msg = ipcQueue.front();
    ipcQueue.pop();
    debugStack.push("Received: " + msg);
    cout << "Message Received: " << msg << endl;
}

void showQueue() {
    if (ipcQueue.empty()) {
        cout << "Queue Empty\n";
        return;
    }
    queue<string> temp = ipcQueue;
    while (!temp.empty()) {
        cout << temp.front() << endl;
        temp.pop();
    }
}

void showDebugHistory() {
    if (debugStack.empty()) {
        cout << "No Debug History\n";
        return;
    }
    stack<string> temp = debugStack;
    while (!temp.empty()) {
        cout << temp.top() << endl;
        temp.pop();
    }
}

int main() {
    int choice;
    while (true) {
        cout << "\n1.Send Message\n2.Receive Message\n3.Show Queue\n4.Show Debug History\n5.Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1) sendMessage();
        else if (choice == 2) receiveMessage();
        else if (choice == 3) showQueue();
        else if (choice == 4) showDebugHistory();
        else if (choice == 5) break;
        else cout << "Invalid Choice\n";
    }
    return 0;
}
