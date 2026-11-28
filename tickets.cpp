commit 4 
#include <iostream>
#include <string>
#include <queue>
#include <vector>
#include <utility>
#include <sstream>
#include <cstdlib>
using namespace std;


struct tkt {
    int id;
    string name;
    string problem;
    int ergency;
    bool done;
    tkt* next;
};
// done is the state of the ticket so true means alr done
tkt* head = nullptr;

queue<tkt*> normalQueue;
vector<tkt*> heap;
int nextId = 1;


void listend(tkt* t) {
    t->next = nullptr;
    if (head == nullptr) {
        head = t;
        return;
    }

    
    tkt* current = head;
    while (current->next != nullptr)
      {
        current = current->next;
      }
current->next = t;
}

tkt* findTicket(int id) {
    tkt* current = head;

    while (current != nullptr)
      {
        if (current->id == id) {
            return current;
        }

        current = current->next;
       }

    return nullptr;
}

// the higher ergency goes first but the equal uses the old id
bool isBefore(tkt* a, tkt* b) {
    if (a->ergency != b->ergency) 
    {
        return a->ergency > b->ergency;
    }
    return a->id < b->id;
}

//put the ergent ticket up
void heapPush(tkt* t) {
    heap.push_back(t);
    int i = heap.size() - 1;

    while (i > 0) 
    {
       int parent = (i - 1) / 2;

        if (!isBefore(heap[i], heap[parent]))
         {
            break;
        }

        swap(heap[i], heap[parent]);
        i = parent;
    }
}

// puts normal tickets in queue and working urgent tickets in heap 
void urgencysort() {
    normalQueue = queue<tkt*>();
    heap.clear();

    tkt* current = head;

    while (current != nullptr) 
    {
        if (current->done == false) 
        {
            if (current->ergency == 1) 
            {
                normalQueue.push(current);
            }
            else if (current->ergency == 2 || current->ergency == 3)
             {
           heapPush(current);
       }
        }
        current = current->next; 
    } }

// Read text and see if empty 
string gettxt(string Q) {
    string text;

    while (true) {
        cout << Q;

        if (!getline(cin, text)) 
        {
            cout << " error \n";
            exit(1);
        }

        if (text.find_first_not_of(" \t\r") != string::npos)
         {
            return text;
        }

        cout << "not empty.\n";
    }
}

//read num for status and ergency 0,1 123  or ticket id
int getnum(string Q, int low, int high) {
    while (true)
     {
        string text = gettxt(Q);
        stringstream input(text);
        int number;
        char extra;

        if (input >> number && !(input >> extra)) 
        {
            if (number >= low && number <= high)
             {
                return number;
            }
        }

        cout << "enter number from " << low << " to " << high << ".\n";
    }
}
//for one ticket 
void print(tkt* t) {
    cout << "id " << t->id
         << " name " << t->name
         << " issue" << t->problem
         << "ergency " << t->ergency;

    if (t->done)
     {
        cout << " | Done\n";
    }
    else {
        cout << " | Open\n";
    }
}

void add() {
    tkt details;
    details.name = gettxt("name");
    details.problem = gettxt("issue");
    details.ergency = getnum("ergency level 1,2,3 normal,high,critical", 1, 3);

    tkt* t = new tkt;
    t->id = nextId++;
    t->name = details.name;
    t->problem = details.problem;
    t->ergency = details.ergency;
    t->done = false;

    listend(t);
    urgencysort();
 cout << "ticket added ";
}

void edit() {
    int id = getnum("ticket to edit: ", 1, 100000);
    tkt* t = findTicket(id);

    if (t == nullptr)
     {
        cout << "wrong id";
        return;
    }

    string name = gettxt("new name");
    string problem = gettxt("new issue ");
    int ergency = getnum("new ergency", 1, 3);
    int done = getnum("are u done ?? (0 no, 1 yes): ", 0, 1);

    t->name = name;
    t->problem = problem;
    t->ergency = ergency;
    t->done = (done == 1);

    urgencysort();
    cout << "updated correctly ";
}

void dell() {
    int id = getnum("ticket to delete: ", 1, 100000);
    tkt* previous = nullptr;
    tkt* current = head;

    while (current != nullptr && current->id != id)
     {
        previous = current;
        current = current->next;
    }

    if (current == nullptr) 
    {
        cout << "wrong id";
        return;
    }

    if (previous == nullptr)
     {
        head = current->next;
    }
    else {
        previous->next = current->next;
    }

    delete current;
    urgencysort();
    cout << "deleted correctly";
}

// print all tickets 
void printall() {
    if (head == nullptr)
     {
        cout << "zero tickets\t \n";
        return;
    }
    tkt* current = head;

    while (current != nullptr) 
    {
        print(current);
        current = current->next;
    }
}

void searchTickets() {
    int id = getnum("ticket to search ", 1, 100000);
    tkt* t = findTicket(id);

    if (t == nullptr)
     {
        cout << " no ticket found.\n";
    }
    else {
        print(t);
    }
}

void donext() {
    tkt* t = nullptr;

    if (!heap.empty()) {
        t = heap[0];
    }
    else if (!normalQueue.empty()) {
        t = normalQueue.front();
    }
    else {
        cout << "no tickets\n";
        return;
    }

    t->done = true;
    urgencysort();
    cout << "done ";
    print(t);
}

int main() {
    int choice = 0;

    while (choice != 7) 
    {
        cout << "\n1 add\n2 edit\n3 delete\n4 print all\n5 search\n6 handle next\n7 exit\n";

        choice = getnum("choose ", 1, 7);

        if (choice == 1) add();
        else if (choice == 2) edit();
        else if (choice == 3) dell();
        else if (choice == 4) printall();
        else if (choice == 5) searchTickets();
        else if (choice == 6) donext();
    }

    return 0;
}
