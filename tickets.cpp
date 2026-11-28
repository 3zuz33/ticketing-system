#include <iostream>
#include <string>
#include <queue>
#include <vector>
#include <utility>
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

int main() {
    return 0;
}
