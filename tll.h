// Templated Linked List Classes    by Alan Baylis 2001

#ifndef TLLH
#define TLLH

enum {smaller, bigger, same};     // Used for the compare functions

template <class T>
class Node
{
public:
   Node(){}
   virtual ~Node(){}
   virtual Node * Insert(T * pNewObject)=0;
   virtual T * Get(int val) = 0;
   private:
};

template <class T>
class InternalNode: public Node<T>
{
public:
  InternalNode(T * pNewObject, Node<T> * pNext);
  ~InternalNode() { delete pMyNext; delete pThisObject;}
  virtual Node<T>  * Insert(T * pNewObject);
  virtual T * Get(int val)
  {
    if (pThisObject->GetMyPosition() == val)
      return pThisObject;
    else
      return pMyNext->Get(val);
  }
private:
  T * pThisObject;
  Node<T> * pMyNext;
};

template <class T>
InternalNode<T>::InternalNode(T * pNewObject, Node<T> * pNext):
pThisObject(pNewObject),pMyNext(pNext)
{
}

template <class T>
Node<T> * InternalNode<T>::Insert(T * pNewObject)
{
  int answer = pThisObject->Compare(*pNewObject);
  switch(answer)
  {
    case same:
    case bigger:
    {
      InternalNode<T> * internal = new InternalNode<T>(pNewObject, this);
      return internal;
    }
    case smaller:
      pMyNext = pMyNext->Insert(pNewObject);
    return this;
  }
  return this;
}

template <class T>
class TailNode: public Node<T>
{
public:
  TailNode(){}
  ~TailNode(){}
  virtual Node<T> * Insert(T * pNewObject);
  virtual T * Get(int val) {T * pNewObject = new T(); return pNewObject;}
private:
};

template <class T>
Node<T> * TailNode<T>::Insert(T * pNewObject)
{
  InternalNode<T> * internal = new InternalNode<T>(pNewObject, this);
  return internal;
}

template <class T>
class HeadNode: public Node<T>
{
public:
  HeadNode();
  ~HeadNode() { delete pMyNext;}
  virtual Node<T> * Insert(T * pNewObject);
  virtual T * Get(int val) { return pMyNext->Get(val); }
private:
  Node<T> * pMyNext;
};

template <class T>
HeadNode<T>::HeadNode()
{
  pMyNext = new TailNode<T>;
}

template <class T>
Node<T> * HeadNode<T>::Insert(T * pNewObject)
{
  pMyNext = pMyNext->Insert(pNewObject);
  return this;
}

template <class T>
class LinkedList
{
public:
  LinkedList();
  ~LinkedList() { delete pMyHead;}
  void Insert(T * pNewObject);
  T * Get(int val) { return pMyHead->Get(val); }
private:
  HeadNode<T> * pMyHead;
};

template <class T>
LinkedList<T>::LinkedList()
{
  pMyHead = new HeadNode<T>;
}

template <class T>
void LinkedList<T>::Insert(T * pNewObject)
{
  pMyHead->Insert(pNewObject);
}

#endif