/**********************************************************************
** File:      Stack.cpp
** Project:   CMSC 202 Project 5, Fall 2024
** Author:    Christian Wilkins
** Date:      12/1/2024
** Section:   11
** E-mail:    cwilkin2@umbc.edu
**
** This file contains the function definitions and signatures
** of the Stack and Node classes. This file contains the constructor,
** destructor, accessors, and mutators of the Node class. For the Stack
** class, this file contains the constructor, destructor, copy
** constructor, overloaded assignment operator, display (to display
** the data of Nodes), Pop (to remove the top node of the stack,
** RemoveBottom (to remove the bottom node of the stack), Push (to
** add nodes ot the stack), Peek (to see the top node's data), 
** At (to return the data of a node at a specific index), IsEmpty
** to check if a stack has nodes), and GetSize (to return the size
** of the stack). 
**
**
***********************************************************************/


#include <iostream>
#include <stdexcept>

using namespace std;


//Templated node class used in templated linked list
template <class T>
class Node {
public:
  Node( const T& data ); //Constructor
  T& GetData(); //Gets data from node
  void SetData( const T& data ); //Sets data in node
  Node<T>* GetNext(); //Gets next pointer
  void SetNext( Node<T>* next ); //Sets next pointer
private:
  T m_data;
  Node<T>* m_next;
};

//Overloaded constructor for Node
template <class T>
Node<T>::Node( const T& data ) {
  m_data = data;
  m_next = NULL;
}

//Returns the data from a Node
template <class T>
T& Node<T>::GetData() {
  return m_data;
}


//Sets the data in a Node
template <class T>
void Node<T>::SetData(const T& data ) {
  m_data = data;
}

//Gets the pointer to the next Node
template <class T>
Node<T>* Node<T>::GetNext() {
  return m_next;
}

//Sets the next Node
template <class T>
void Node<T>::SetNext( Node<T>* next ) {
  m_next = next;
}

//**********Stack Class Declaration***********
template <typename T> //Indicates linked list is templated
class Stack {
public:
  // Name: Stack (Default constructor)
  // Description: Creates a new Stack object
  // Preconditions: None
  // Postconditions: Creates a new Stack object
  Stack();
  // Name: ~Stack
  // Description: Stack destructor - deallocates all nodes in linked list
  // Preconditions: None
  // Postconditions: All nodes are deleted. Size is 0. No memory leaks.
  ~Stack();
  // Name: Stack (Copy constructor)
  // Description: Creates a new Stack object based on existing stack
  // Preconditions: None
  // Postconditions: Creates a new Stack object from existing stack
  //                 in separate memory space
  Stack(const Stack& source);
  // Name: Stack<T>& operator= (Assignment operator)
  // Description: Makes two stacks identical based on source.
  // Preconditions: None
  // Postconditions: Two stacks with same number of nodes and same values
  //                 in each node in a separate memory space
  Stack<T>& operator=(const Stack& other);
  // Name: Push
  // Description: Adds a new node to the top of the stack
  // Preconditions: None
  // Postconditions: Adds a new node to the top of the stack
  void Push(const T& value);
  // Name: Pop
  // Description: If stack is empty, throw runtime_error("Stack is empty");
  //              Temporarily stores data from node at the top of the stack.
  //              Removes the node from the top of the stack. Returns the stored data.
  // Preconditions: Stack has at least one node
  // Postconditions: See description 
  T Pop();
  // Name: Peek
  // Description: If stack is empty, throw runtime_error("Stack is empty");
  //              Returns the stored data from top node.
  // Preconditions: Stack has at least one node
  // Postconditions: See description
  T Peek() const;
  // Name: At
  // Description: If stack is empty, throw runtime_error("Stack is empty")
  //              Returns stored data from number of the node passed to function.
  //              At(3) would return the data from the fourth node.
  // Preconditions: Stack has at least one node
  // Postconditions: Returns data from number of node starting at m_top
  T At(int num);
  // Name: IsEmpty
  // Description: Returns if the stack has any nodes.
  // Preconditions: Stack has at least one node
  // Postconditions: If stack has no nodes, returns true. Else false.
  bool IsEmpty() const;
  // Name: RemoveBottom
  // Description: If stack is empty, throw runtime_error("Stack is empty")
  //              Temporarily stores data from node at the bottom of the stack.
  //              Removes node from bottom of the stack. Returns the stored data.
  //              Similar to Pop but opposite end of stack
  // Preconditions: Stack has at least one node
  // Postconditions: Removes node from bottom of stack and returns data
  T RemoveBottom();
  // Name: Display
  // Description: If stack is empty, outputs that the stack is empty
  //              Otherwise, iterates through stack and displays data in each node
  // Preconditions: Stack has at least one node
  // Postconditions: Displays data from each node in stack
  void Display();
  // Name: GetSize
  // Description: Returns the number of nodes in the stack
  // Preconditions: None
  // Postconditions: Returns the number of nodes in the stack.
  size_t GetSize() const;  
private:
  Node<T>* m_top; //Top node in stack
  size_t m_size; //Number of nodes in stack
};

//*********************STACK FUNCTIONS IMPLEMENTED HERE******************

// Stack - Default constructor
// Creates a new Stack object
template <class T>
Stack<T>::Stack()
{
  m_top = nullptr;
  m_size = 0;
}


// ~Stack - Destructor
// Deallocates all nodes in linked list
template <class T>
Stack<T>::~Stack()
{
  // When the top = nullptr, the list will be be fully de-allocated
  // Loop until the list is fully de-allocated
  while (m_top != NULL)
  {
    Node<T> *temp = m_top;             // New node to be the placeholder for m_top

    // Shift m_top to be the next node
    m_top = m_top->GetNext();

    // Delete the previous m_top
    delete temp;
    temp = NULL;
    m_size--;
  }
  // After list is fully de-allocated, set everything equal to 0 or nullptr
  m_top = nullptr;
  m_size = 0;

}


// Stack - Copy constructor
// Creates a new Stack object based on existing stack
template <class T>
Stack<T>::Stack(const Stack& source)
{
  T tempVal;                           // Placeholder for value to be made into node
  Node<T> *tempNode = source.m_top;    // Temp Node to iterate through stack
  Stack<T> *temp = new Stack();        // Create a temporary stack for ordering nodes

  // Initialize member variables
  m_top = nullptr;
  m_size = 0;

  // Add every node in source to the temp stack
  for (size_t iterator = 0; iterator < source.m_size; iterator++)
  {
    tempVal = tempNode->GetData();
    tempNode = tempNode->GetNext();
    temp->Push(tempVal);
  }

  // Reset tempNode
  tempNode = temp->m_top;

  // Everything added to temp stack was in reverse order
  // of how it should be, so now we copy from temp to our
  // copy stack so that the nodes will be in the correct order
  for (size_t iterator = 0; iterator < temp->m_size; iterator++)
  {
    tempVal = tempNode->GetData();
    tempNode = tempNode->GetNext();
    this->Push(tempVal);
  }

  // Deallocate the temp stack
  delete temp;
}


// Stack<T>& operator= - Overloaded Assignment operator
// Makes two stacks identical based on source
template <class T>
Stack<T>& Stack<T>::operator=(const Stack& other)
{
  Node<T> *tempNode = other.m_top;         // Temporary Node to iterate through stack

  // Iterate through other stack and add Nodes to this starting at bottom
  for (size_t iterator = other.m_size; iterator > 0; iterator--)
  {
    // Iterate through to reach end of the stack
    for (size_t iteratorTwo = 0; iteratorTwo < iterator-1; iteratorTwo++)
    {
      tempNode = tempNode->GetNext();
    }

    // Add the node and it's data to this stack
    Push(tempNode->GetData());

    // Reset temp node
    tempNode = other.m_top;
  }
  
  return *this;
}


// Push
// Adds a new node to the top of the stack
template <class T>
void Stack<T>::Push(const T& value)
{
  const int LONE_NODE = 1;          // Size of the List for Node to be by itself
  Node<T> *temp = new Node(value);  // Node from value passed to push
  
  m_size++;

  // Check if size would make new node the only in the stack
  if (m_size == LONE_NODE)
  {
    m_top = temp;
  }

  // Otherwise connect it to previous m_top
  else if (m_size > LONE_NODE)
  {
    Node<T> *tempPtr = m_top;     // Temp node to iterate through stack
    m_top = temp;
    temp->SetNext(tempPtr);
  }
}


// Pop
// Removes the node from the top of the stack and returns stored data
template <class T>
T Stack<T>::Pop()
{
  T data = m_top->GetData();      // Data from m_top

  // Check if there are any nodes
  if (m_size == 0)
  {
    throw runtime_error("Stack is Empty");
  }
  
  else
  {
    // Move m_top to the next node
    Node<T> *temp = m_top;       // Temp node to iterate through stack
    m_top = m_top->GetNext();

    // Delete original m_top and reduce size
    delete temp;
    temp = NULL;
    m_size--;
    
    return data;
  }
}

  
// Peek
// Returns the stored data from top node
template <class T>
T Stack<T>::Peek() const
{
  // Check if the stack is empty
  if (m_size == 0)
  {
    throw runtime_error("Stack is Empty");
  }

  // Return data otherwise
  else
  {
    return m_top->GetData();
  }
}

  
// At
// Returns data from number of node starting at m_top
template <class T>
T Stack<T>::At(int num)
{
  Node<T> *tempNode = m_top;    // Temp Node to iterate through stack
  T data;                       // Data at specific Node

  // Check if stack is empty
  if (m_size == 0)
  {
    throw runtime_error("Stack is Empty");
  }

  // Iterate through stack until reaching desired node
  else
  {
    for (int iterator = 0; iterator < num; iterator++)
    {
      tempNode = tempNode->GetNext();
    }

    // Store and return requested data
    data = tempNode->GetData();
    return data;
  }
}


// IsEmpty
// Returns if the stack has any nodes
template <class T>
bool Stack<T>::IsEmpty() const
{
  // No nodes in stack
  if (m_size == 0)
  {
    return true;
  }

  // More than 0 nodes
  else
  {
    return false;
  }
}


// RemoveBottom
// Removes node from bottom of stack and returns data
template <class T>
T Stack<T>::RemoveBottom()
{
  size_t secondToLast = m_size-2;   // For iterating to second to last node in stack
  Node<T> *temp = m_top;            // Temporary node to iterate through stack
  Node<T> *tempTwo = m_top;         // Temp node to iterate until second to last node
  T data;                           // To store data from removed node

  // Check if stack is empty or not
  if (m_size == 0)
  {
    throw runtime_error("Stack is Empty");
  }

  else
  {
    // Iterate through stack until reaching second to last node
    for (size_t iterator = secondToLast; iterator > 0; iterator--)
    {
      temp = temp->GetNext();
      tempTwo = tempTwo->GetNext();
    }

    // Setting temp to the last node
    temp = temp->GetNext();

    // Unlinking the last node from stack
    tempTwo->SetNext(NULL);
    
    // Store node's data
    data = temp->GetData();

    // Deallocate temp data and reduce m_size
    delete temp;
    temp = NULL;
    m_size--;

    return data;
  }
}

  
// Display
// Iterates through stack and displays data in each node
template <class T>
void Stack<T>::Display()
{
  int nodeIndex = 0;    // Index of the specific node
  
  if (m_size == 0)
  {
    cout << "Empty Stack" << endl;
  }

  // Iterate through the stack and print the details of each node
  else
  {
    Node<T> *temp = m_top; // Temporary variable to iterate through the stack

    // Iterate until temp reaches end of stack
    while (temp != NULL)
    {
      // Output data of Node
      cout << At(nodeIndex) << endl;
      temp = temp->GetNext();
      nodeIndex++;
    }
    delete temp;
  }
}

  
// GetSize
// Returns the number of nodes in the stack
template <class T>
size_t Stack<T>::GetSize() const
{
  // Return size of the Stack (number of nodes)
  return m_size;
}

  
