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
    return GetNode(Size() - 1);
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
    return GetNode(Size() / 2);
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

int main() {
  clsDblLinkedList<int> MydblLinkedList;

  MydblLinkedList.InsertAtBeginning(5);
  MydblLinkedList.InsertAtBeginning(4);
  MydblLinkedList.InsertAtBeginning(3);
  MydblLinkedList.InsertAtBeginning(2);
  MydblLinkedList.InsertAtBeginning(1);

  cout << "\nLinked List Contenet:\n";
  MydblLinkedList.PrintList();

  clsDblLinkedList<int>::Node *N1 = MydblLinkedList.Find(2);

  if (N1 != NULL)
    cout << "\nNode with value 2 is Found :-)\n";
  else
    cout << "\nNode Is not found :-(\n";

  MydblLinkedList.InsertAfter(N1, 500);
  cout << "\nAfter Inserting 500 after 2:\n";
  MydblLinkedList.PrintList();

  MydblLinkedList.InsertAtEnd(700);
  cout << "\nAfter Inserting 700 at end:\n";
  MydblLinkedList.PrintList();

  clsDblLinkedList<int>::Node *N2 = MydblLinkedList.Find(4);
  MydblLinkedList.DeleteNode(N2);
  cout << "\nAfter Deleting 4:\n";
  MydblLinkedList.PrintList();

  MydblLinkedList.DeleteFirstNode();
  cout << "\nAfter Deleting First Node:\n";
  MydblLinkedList.PrintList();

  cout << "\nAfter Deleting Last Node:\n";
  MydblLinkedList.DeleteLastNode();
  MydblLinkedList.PrintList();

  cout << "\nNumber of items in the linked list = " << MydblLinkedList.Size()
       << endl;

  if (MydblLinkedList.IsEmpty())
    cout << "\n\nYes List is Empty.\n";
  else
    cout << "\n\nNo List is not Empty.\n";

  cout << "\nNumber of items in the linked list = " << MydblLinkedList.Size();
  cout << "\nExecuting .Clear()";
  MydblLinkedList.Clear();
  cout << "\nNumber of items in the linked list = " << MydblLinkedList.Size();

  MydblLinkedList.InsertAtBeginning(5);
  MydblLinkedList.InsertAtBeginning(4);
  MydblLinkedList.InsertAtBeginning(3);
  MydblLinkedList.InsertAtBeginning(2);
  MydblLinkedList.InsertAtBeginning(1);

  MydblLinkedList.PrintList();

  MydblLinkedList.Reverse();

  MydblLinkedList.PrintList();

  clsDblLinkedList<int>::Node *N = MydblLinkedList.GetNode(2);
  cout << "\nNode value is: " << N->Data << endl;

  cout << "\nItem(2) Value is: " << MydblLinkedList.GetItem(2);

  cout << "\nLinked List Contenet:\n";
  MydblLinkedList.PrintList();
  MydblLinkedList.UpdateItem(2, 500);
  MydblLinkedList.PrintList();


  cout << "\nLinked List Contenet:\n";
  MydblLinkedList.PrintList();
  MydblLinkedList.InsertAfter(3, 700);
  MydblLinkedList.PrintList();
}