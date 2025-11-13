#include <iostream>
using namespace std;

template <typename T> class clsDblLinkedList {
protected:
  int _Size = 0;

public:
  class Node {
  public:
    T Data;
    Node *Next;
    Node *Prev;
    bool Empty() {
      Node *ThisNode = this;
      return ThisNode == NULL;
    }
  };

  void PrintList() {
    Node *Temp = Head;
    cout << "NULL <--> ";
    while (Temp != NULL) {
      cout << Temp->Data << " <--> ";
      Temp = Temp->Next;
    }
    cout << "NULL\n";
    delete Temp;
  }

  void InsertAtBeginning(T Data) {
    Node *NewNode = new Node();
    NewNode->Data = Data;
    NewNode->Prev = NULL;
    NewNode->Next = Head;
    if (!Head->Empty()) {
      Head->Prev = NewNode;
    }
    Head = NewNode;
    _Size++;
  }

  Node *Find(T Data) {
    Node *Temp = Head;
    while (!Temp->Empty()) {
      if (Temp->Data == Data) {
        return Temp;
      }
      Temp = Temp->Next;
    }
    return NULL;
  }

  void InsertAfter(Node *PrevNode, T Data) {
    if (PrevNode->Empty()) {
      return;
    }
    Node *NewNode = new Node();
    NewNode->Data = Data;
    NewNode->Next = PrevNode->Next;
    NewNode->Prev = PrevNode;
    if (!PrevNode->Next->Empty()) {
      PrevNode->Next->Prev = NewNode;
    }
    PrevNode->Next = NewNode;
    _Size++;
  }

  Node *GetLastNode() {
    if (Head->Empty()) {
      return NULL;
    }
    Node *LastNode = Head;
    while (LastNode->Next != NULL) {
      LastNode = LastNode->Next;
    }
    return LastNode;
  }

  void InsertAtEnd(T Data) {
    Node *NewNode = new Node();
    NewNode->Data = Data;
    _Size++;
    if (Head->Empty()) {
      Head = NewNode;
      return;
    }
    Node *LastNode = GetLastNode();
    LastNode->Next = NewNode;
    NewNode->Prev = LastNode;
  }

  void DeleteNode(Node *NodeToDelete) {
    if (NodeToDelete->Empty()) {
      return;
    }
    if (NodeToDelete == Head) {
      Head = NodeToDelete->Next;
    } else {
      if (NodeToDelete->Next != NULL) {
        NodeToDelete->Next->Prev = NodeToDelete->Prev;
      }
      if (NodeToDelete->Prev != NULL) {
        NodeToDelete->Prev->Next = NodeToDelete->Next;
      }
    }
    delete NodeToDelete;
    _Size--;
  }

  void DeleteFirstNode() {
    if (Head->Empty()) {
      return;
    }
    Node *Temp = Head;
    if (Head->Next == NULL) {
      Head = NULL;
    } else {
      Temp->Next->Prev = NULL;
      Head = Temp->Next;
    }
    delete Temp;
    _Size--;
  }

  void DeleteLastNode() {
    if (Head->Empty()) {
      return;
    }
    _Size--;
    if (Head->Next == NULL) {
      delete Head;
      Head = NULL;
      return;
    }
    Node *LastNode = GetLastNode();
    LastNode->Prev->Next = NULL;
    delete LastNode;
  }

  int Size() { return _Size; }

  Node *GetMidNode() {
    int MidSize = Size(Head) / 2;
    Node *MidNode = Head;
    for (int i = 0; i < MidSize; i++) {
      MidNode = MidNode->Next;
    }
    return MidNode;
  }

  void DeleteMidNode(Node *Head) {
    if (Head->Empty() || Head->Next == NULL || Head->Next->Next == NULL) {
      return;
    }
    Node *MidNode = GetMidNode(Head);
    DeleteNode(Head, MidNode);
  }

  bool IsEmpty() {
    return !_Size;
    // return _Size == 0;
    // return Head == NULL;
  }

  void Clear() {
    while (!IsEmpty()) {
      DeleteFirstNode();
    }
  }

  void Reverse() {
    Node *Current = Head;
    while (Current != NULL) {
      Node *Temp = Current->Prev;

      Current->Prev = Current->Next;
      Current->Next = Temp;

      if (Current->Prev == NULL) {
        Head = Current;
      }

      Current = Current->Prev;
    }
  }

  // void Reverse() {
  //   Node *current = ead;
  //   Node *temp = nullptr;
  //   while (current != nullptr) {
  //     temp = current->prev;
  //     current->prev = current->next;
  //     current->next = temp;
  //     current = current->prev;
  //   }

  //   if (temp != nullptr) {
  //     head = temp->prev;
  //   }
  // }

  Node *GetNode(int Index) {
    if (_Size < Index || Head->Empty()) {
      return NULL;
    }
    Node *Current = Head;
    for (int i = 0; i < Index; i++) {
      Current = Current->Next;
    }
    return Current;
  }

  // Node *GetNode(int Index) {
  //   int Counter = 0;

  //   if (Index > _Size - 1 || Index < 0)
  //     return NULL;

  //   Node *Current = head;
  //   while (Current != NULL && (Current->next != NULL)) {

  //     if (Counter == Index)
  //       break;

  //     Current = Current->next;
  //     Counter++;
  //   }

  //   return Current;
  // }

  T GetItem(int Index) {
    Node* Current = GetNode(Index);
    if (Current == NULL) {
      return (T)NULL;
    }
    return GetNode(Index)->Data;
  }

  bool UpdateItem(int Index, T NewData) {
    Node* ItemNode = GetNode(Index);
    if(ItemNode == NULL) {
      return false;
    }
    GetNode(Index)->Data = NewData;
    return true;
  }

  bool InsertAfter(int Index, T Data) {
    Node* ItemNode = GetNode(Index);
    if(ItemNode != NULL) {
      InsertAfter(ItemNode, Data);
      return true;
    }
    return false;
  }
private:
  Node *Head = NULL;
};

template <typename T> class clsMyQueue {
protected:
  clsDblLinkedList<T> _Queue;
public:
  void Push(T Data) {
    _Queue.InsertAtEnd(Data);
  }

  void Pop() {
    _Queue.DeleteFirstNode();
  }

  int Size() {
    return _Queue.Size();
  }

  T Front() {
    return _Queue.GetItem(0);
  }

  T Back() {
    return _Queue.GetItem(Size() - 1);
  }

  bool IsEmpty() {
    return _Queue.IsEmpty();
  }

  void Print() {
    _Queue.PrintList();
  }

  T GetItem(int Index) {
    return _Queue.GetItem(Index);
  }

  void Reverse() {
    _Queue.Reverse();
  }

  bool UpdateItem(int Index, T NewData) {
    return _Queue.UpdateItem(Index, NewData);
  }

  bool InsertAfter(int Index, T Data) {
    return _Queue.InsertAfter(Index, Data);
  }

  void InsertAtFront(T Data) {
    _Queue.InsertAtBeginning(Data);
  }

  void InsertAtBack(T Data) {
    _Queue.InsertAtEnd(Data);
  }

  void Clear() {
    _Queue.Clear();
  }
};

template <typename T> class clsMyStack : public clsMyQueue<T> {
private:
  using clsMyQueue <T>::Front;
  using clsMyQueue <T>::Back;
  using clsMyQueue <T>::Push;
public:
  void Push(T Data) {
    clsMyQueue<T>::_Queue.InsertAtBeginning(Data);
  }

  T Top() {
    return clsMyQueue<T>::Front();
  }

  T Bottom() {
    return clsMyQueue<T>::Back();
  }
};

int main() {
  clsMyStack <int> MyStack;

  MyStack.Push(10);
  MyStack.Push(20);
  MyStack.Push(30);
  MyStack.Push(40);
  MyStack.Push(50);

  cout << "\nStack: \n";
  MyStack.Print();

  cout << "\nStack Size: " << MyStack.Size();
  cout << "\nStack Top: " << MyStack.Top();
  cout << "\nStack Bottom: " << MyStack.Bottom();

  MyStack.Pop();

  cout << "\n\nStack after pop() : \n";
  MyStack.Print();

  //Extension #1
  cout << "\n\nItem(2) : " << MyStack.GetItem(2);

  //Extension #2
  MyStack.Reverse();
  cout << "\n\nStack after reverse() : \n";
  MyStack.Print();

  //Extension #3
  MyStack.UpdateItem(2, 600);
  cout << "\n\nStack after updating Item(2) to 600 : \n";
  MyStack.Print();

  //Extension #4
  MyStack.InsertAfter(2, 800);
  cout << "\n\nStack after Inserting 800 after Item(2) : \n";
  MyStack.Print();


  //Extension #5
  MyStack.InsertAtFront(1000);
  cout << "\n\nStack after Inserting 1000 at top: \n";
  MyStack.Print();

  //Extension #6
  MyStack.InsertAtBack(2000);
  cout << "\n\nStack after Inserting 2000 at bottom: \n";
  MyStack.Print();

  //Extension #7
  MyStack.Clear();
  cout << "\n\nStack after Clear(): \n";
  MyStack.Print();
}