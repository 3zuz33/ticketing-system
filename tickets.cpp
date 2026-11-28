#include <iostream>
#include <string>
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

int main() {
    return 0;
}
