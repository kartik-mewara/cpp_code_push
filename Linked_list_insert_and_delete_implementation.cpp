#include<iostream>
using namespace std;

struct Node{
    int data;
    Node* next;
    Node(int value): data(value),next(nullptr){}
};


void insertNode(Node*& head,int value){
    Node* n = new Node(value);
    if(head == nullptr)
    {
        head =n;
        return ;
    }
    Node* curr = head;
    while(curr->next!=nullptr)
    {
        curr = curr->next;
    }
    
    curr->next = n;
}


void print(Node* head){
    Node* temp = head;
    while(temp !=nullptr)
    {
        cout<<temp->data<<"->";
        temp=temp->next;
    }
    cout<<endl;
}


void deleteNode(Node*& head, int value)
{
    if (head == nullptr)
    {
        cout << "No node to delete" << endl;
        return;
    }

    // Case 1: Delete the head node
    if (head->data == value)
    {
        Node* temp = head;
        head = head->next;

        delete temp;
        return;
    }

    // Case 2: Delete any other node
    Node* curr = head;

    // Find the node whose NEXT node contains the value
    while (curr->next != nullptr &&
           curr->next->data != value)
    {
        curr = curr->next;
    }

    // Value not found
    if (curr->next == nullptr)
    {
        cout << "Value not found" << endl;
        return;
    }

    Node* temp = curr->next;

    // Connect previous node to the next node
    curr->next = temp->next;

    // Free memory
    delete temp;
}



int main()
{
    
    Node* head = nullptr;
    insertNode(head,10);
    insertNode(head,20);
    insertNode(head,30);
    print(head);
    deleteNode(head,30);
    print(head);
    
}