#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next;
};

class LinkedList {
private:
    Node* head;
    
public:
    LinkedList() {
        head = nullptr;
    }
    
    ~LinkedList() {
        Node* temp = head;
        while (temp != nullptr) {
            Node* nextNode = temp->next;
            delete temp;
            temp = nextNode;
        }
    }
    
    void add(int data) {
        Node* newNode = new Node();
        newNode->data = data;
        newNode->next = nullptr;
        
        if (head == nullptr) {
            head = newNode;
        } else {
            Node* temp = head;
            while (temp->next != nullptr) {
                temp = temp->next;
            }
            temp->next = newNode;
        }
    }
    
    void display() {
        Node* temp = head;
        cout << "List: ";
        while (temp != nullptr) {
            cout << temp->data << " ";
            temp = temp->next;
        }
        cout << endl;
    }
    
    // Bubble Sort
    void bubbleSort() {
        if (head == nullptr) return;
        
        bool swapped;
        Node* ptr1;
        Node* ptr2 = nullptr;
        
        do {
            swapped = false;
            ptr1 = head;
            
            while (ptr1->next != ptr2) {
                if (ptr1->data > ptr1->next->data) {
                    int temp = ptr1->data;
                    ptr1->data = ptr1->next->data;
                    ptr1->next->data = temp;
                    swapped = true;
                }
                ptr1 = ptr1->next;
            }
            ptr2 = ptr1;
        } while (swapped);
    }
    
    // Selection Sort
    void selectionSort() {
        Node* temp = head;
        
        while (temp != nullptr) {
            Node* min = temp;
            Node* r = temp->next;
            
            while (r != nullptr) {
                if (min->data > r->data) {
                    min = r;
                }
                r = r->next;
            }
            
            int x = temp->data;
            temp->data = min->data;
            min->data = x;
            temp = temp->next;
        }
    }
    
    // Insertion Sort
    void insertionSort() {
        if (head == nullptr || head->next == nullptr) return;
        
        Node* sorted = nullptr;
        Node* current = head;
        
        while (current != nullptr) {
            Node* next = current->next;
            
            if (sorted == nullptr || sorted->data >= current->data) {
                current->next = sorted;
                sorted = current;
            } else {
                Node* temp = sorted;
                while (temp->next != nullptr && temp->next->data < current->data) {
                    temp = temp->next;
                }
                current->next = temp->next;
                temp->next = current;
            }
            current = next;
        }
        head = sorted;
    }
    
    // Linear Search
    int linearSearch(int key) {
        Node* temp = head;
        int position = 0;
        
        while (temp != nullptr) {
            if (temp->data == key) {
                return position;
            }
            temp = temp->next;
            position++;
        }
        return -1;
    }
    
    // Binary Search (with workaround)
    int binarySearch(int key) {
        int size = getSize();
        int low = 0;
        int high = size - 1;
        
        while (low <= high) {
            int mid = (low + high) / 2;
            Node* midNode = getNodeAt(mid);
            
            if (midNode->data == key) {
                return mid;
            } else if (midNode->data < key) {
                low = mid + 1;
            } else {
                high = mid - 1;
            }
        }
        return -1;
    }
    
    int getSize() {
        int count = 0;
        Node* temp = head;
        while (temp != nullptr) {
            count++;
            temp = temp->next;
        }
        return count;
    }
    
    Node* getNodeAt(int index) {
        Node* temp = head;
        for (int i = 0; i < index; i++) {
            temp = temp->next;
        }
        return temp;
    }
};

int main() {
    LinkedList list;
    
    cout << "=== Testing Bubble Sort ===" << endl;
    list.add(64);
    list.add(34);
    list.add(25);
    list.add(12);
    list.add(22);
    cout << "Before sorting: ";
    list.display();
    list.bubbleSort();
    cout << "After bubble sort: ";
    list.display();
    
    cout << "\n=== Testing Linear Search ===" << endl;
    int pos = list.linearSearch(25);
    if (pos != -1) {
        cout << "Found 25 at position: " << pos << endl;
    } else {
        cout << "25 not found" << endl;
    }
    
    cout << "\n=== Testing Binary Search ===" << endl;
    pos = list.binarySearch(25);
    if (pos != -1) {
        cout << "Found 25 at position: " << pos << endl;
    } else {
        cout << "25 not found" << endl;
    }
    
    cout << "\n=== Testing Selection Sort ===" << endl;
    LinkedList list2;
    list2.add(29);
    list2.add(10);
    list2.add(14);
    list2.add(37);
    list2.add(13);
    cout << "Before sorting: ";
    list2.display();
    list2.selectionSort();
    cout << "After selection sort: ";
    list2.display();
    
    cout << "\n=== Testing Insertion Sort ===" << endl;
    LinkedList list3;
    list3.add(12);
    list3.add(11);
    list3.add(13);
    list3.add(5);
    list3.add(6);
    cout << "Before sorting: ";
    list3.display();
    list3.insertionSort();
    cout << "After insertion sort: ";
    list3.display();
    
    return 0;
}
