//linkedlist that is written as a template 
#ifndef linkedlist_h
#define linkedlist_h

//link of chain: a value + a pointer to the next link
template <typename T>
struct ListNode {
    T data;
    ListNode<T>* next;
};

template <typename T> 
class LinkedList {
    public: 
    LinkedList(){
        head = nullptr;  //creating empty list that doesnt have first  node
        size = 0;
    }
    ~LinkedList(){
        Clear();         //frees up every node when the list is destroyed
    }


//adds an item at the end of the list 
void Add(T item){
    ListNode<T>* node = new ListNode<T>;        //making a new node
    node->data = item;  
    node->next = nullptr;                       //itll be the last one                   
    if (head == nullptr){
        head = node;                            //list was empty
    }else {
        ListNode<T>* last = head;
        while (last->next != nullptr){          //walk to the last node
            last = last->next;
        }
        last->next = node;                      //hang the new node after it 
    }
    size++;
}

//removes the first node that holds item and returns true if found
bool Remove(T item){
    ListNode<T>* previous = nullptr;
    ListNode<T>* current = head;
    while (current != nullptr){
        if (current->data == item){
            if (previous == nullptr){
                head = current->next;           //removing the first node
            } else {
                previous->next = current->next; //skip over cuurrent
            }
            delete current;
            size--;
            return true;
        }
        previous = current;
        current = current->next;
    }
    return false;                               //not in the list
    
}

//deletes all nodes 
void Clear(){
    while (head != nullptr) {
        ListNode<T>* next = head->next;         //remember the next one first 
        delete head;
        head = next;
    }
    size = 0;
}

ListNode<T>* GetHead() const { return head; }
int GetSize() const { return size; }

private: 
    ListNode<T>* head;
    int size;

    //copying is not allowed as two lists would share and delete the same nodes.
    LinkedList(const LinkedList&);
    LinkedList& operator=(const LinkedList&);
};

#endif