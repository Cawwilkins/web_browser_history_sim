/**********************************************************************
** File:      Browser.cpp
** Project:   CMSC 202 Project 5, Fall 2024
** Author:    Christian Wilkins
** Date:      12/1/2024
** Section:   11
** E-mail:    cwilkin2@umbc.edu
**
** This file contains the function definitions for the Browser class.
** This file contains the constructor, destructor, StartBrowser (for
** beginning the loop), Menu (for the main functionality loop), Visit
** (for creating new Navigation Entries), NewVisit (for the user to
** create their own navigation entry), Display (to display the
** contents of the stacks), Back (to go to a website in the back stack),
** Forward (to go to a website in the front stack), GetCurrentPage (to
** return the current page of the user), and LoadFile (for loading the
** website data into a file).
**
**
***********************************************************************/


#include <iostream>
#include <string>
#include <fstream>
#include <iomanip> //For timestamps
#include <chrono> //For timestamps
#include "Browser.h"

using namespace std;


// Browser - Overloaded Constructor
// Creates a new Browser with the filename passed
Browser::Browser(string filename)
{
  // Set m_fileName to passed string
  m_fileName = filename;

  // Set m_currentPage to nullptr because it isnt yet allocated
  m_currentPage = nullptr;
}


// ~Browser - Destructor
// Deallocates all dynamically allocated memory
Browser::~Browser()
{
  // Deallocate the current page and set it to nullptr
  delete m_currentPage;
  m_currentPage = nullptr;

  // Loop through the stack until it is empty
  while (0 < m_backStack.GetSize())
  {
    // Deallocate the data
    delete m_backStack.Peek();

    // Remove the Node
    m_backStack.Pop();
  }

  // Loop through the stack until it is empty
  while (0 < m_forwardStack.GetSize())
  {
    // Deallocate the data
    delete m_forwardStack.Peek();

    // Remove the Node
    m_forwardStack.Pop();
  }
}


// StartBrowser
// Loads the file and calls the menu
void Browser::StartBrowser()
{
  // Load the data file and initialize stacks
  LoadFile();
  cout << "Welcome to the Browser History Simulator" << endl;

  // Display the current website
  cout << endl << "Current Website:" << endl;
  cout << *m_currentPage << endl;

  // Begin main loop by going to Menu
  Menu();
}


// Menu
// Allows browser history to be displayed, go back, go forward, visit a site, or quit
void Browser::Menu()
{
  int userChoice = 0;         // User's menu option
  
  // The possible menu options
  enum actions{DISPLAY = 1, BACK = 2, FORWARD = 3, VISIT = 4, QUIT = 5};

  // Loop until user chooses to quit
  while (userChoice != QUIT)
  {
    cout << "What would you like to do?" << endl
         << "1. Display Browser History?" << endl
         << "2. Go Back" << endl
         << "3. Go Forward" << endl
         << "4. Visit Site" << endl
         << "5. Quit" << endl;
    cin >> userChoice;

    // Run a function if any of the options from the action enum
    // are chosen
    if (userChoice == DISPLAY)
    {
      Display();
    }
    
    else if (userChoice == BACK)
    {
      Back(1);
    }
    
    else if (userChoice == FORWARD)
    {
      Forward(1);
    }
    
    else if (userChoice == VISIT)
    {
      NewVisit();
    }
  }
  cout << "Ending Browser History Simulator" << endl;
}


// Visit
// Dynamically allocates a new NavigationEntry
void Browser::Visit(const string& url, int timestamp)
{
  // Allocate m_currentPage with the Navigation entry
  if (m_currentPage == nullptr)
  {
    m_currentPage = new NavigationEntry(url, timestamp);
  }

  // If it is already allocated, add current page to backStack
  // then update current page
  else
  {
    m_backStack.Push(m_currentPage);
    m_currentPage = new NavigationEntry(url, timestamp);
  }
}


// NewVisit
// Adds user created URL to m_backStack or m_currentPage
void Browser::NewVisit()
{
  string userURL;                 // User's given url

  // Clear the buffer for getline
  cin.ignore();

  // Intake url
  cout << "Enter the URL of the new site:" << endl;
  getline(cin, userURL);

  // Add current page to backstack if it is allocated
  if (m_currentPage != nullptr)
  {
    m_backStack.Push(m_currentPage);
  }

  // For getting the current time
  auto now = chrono::system_clock::now();
  time_t nowAsTimeT = std::chrono::system_clock::to_time_t(now);
  int64_t timestamp = static_cast<int64_t>(nowAsTimeT);

  // Create the new Navigation Entry
  m_currentPage = new NavigationEntry(userURL, timestamp);

  // Output current (updated) website
  cout << "Current Website:" << endl;
  cout << *m_currentPage << endl;
}


// Display
// Displays all of the entries in the back stack and front stack
void Browser::Display()
{
  int index = 0;            // Index of item in stack

  // Back Stack
  cout << endl << "**Back Stack**" << endl;

  // Check if empty or not and output if it is
  if (m_backStack.GetSize() == 0)
  {
    cout << "Empty" << endl;
  }

  // Iterate through stack and output the index and details of node
  else
  {
    for (size_t iterator = 0; iterator < m_backStack.GetSize(); iterator++)
    {
      cout << index+1 << ". ";
      cout << *m_backStack.At(index);
      index++;
    }
  }

  // Reset index
  index = 0;

  // Forward Stack
  cout << endl << "**Forward Stack**" << endl;

  // Check if empty or not and output if it is
  if (m_forwardStack.GetSize() == 0)
  {
    cout << "Empty" << endl;
  }

  // Iterate through stack and output index and details of node
  else
  {
    for (size_t iterator = 0; iterator < m_forwardStack.GetSize(); iterator++)
    {
      cout << index+1 << ". ";
      cout << *m_forwardStack.At(index);
      index++;
    }
  }

  // Current Website
  cout << endl << "Current Website:" << endl;
  cout << *m_currentPage << endl;
}


// Back (steps)
// Moves item from m_currentPage to m_forwardStack and from m_backStack to m_currentPage
NavigationEntry Browser::Back(int steps)
{
  // If the back stack has a node
  if (m_backStack.GetSize() > 0)
  {
    // Continue looping for a desired number of steps
    for (int i = 0; i < steps; i++)
    {
      // Add the current page to the forward stack
      m_forwardStack.Push(m_currentPage);

      // Change current page to top of back stack
      m_currentPage = m_backStack.Pop();
    }
  }

  // Output the current website
  cout << "Current Website: " << endl;
  cout << *m_currentPage << endl;
  
  return *m_currentPage;
}


// Forward (steps)
// Moves item from m_currentPage to m_backStack and from m_forwardStack to m_currentPage
NavigationEntry Browser::Forward(int steps)
{
  // If the forward stack has a node
  if (m_forwardStack.GetSize() > 0)
  {
    // Continue looping for desired number of steps
    for (int i = 0; i < steps; i++)
    {
      // Add the currentpage to the back stack
      m_backStack.Push(m_currentPage);

      // Change current page to the top of forward stack
      m_currentPage = m_forwardStack.Pop();
    }
  }
  
  // Output the current website
  cout << "Current Website: " << endl;
  cout << *m_currentPage << endl;
  
  return *m_currentPage;
}


// GetCurrentPage
// Returns the current page
NavigationEntry Browser::GetCurrentPage() const
{
  // Return the current page
  return *m_currentPage;
}


// LoadFile
// Loads the file using Visit
void Browser::LoadFile()
{
  string temp;                  // Temp variable for getline
  string tempURL;               // Variable to temporarily store the url
  int tempTime;                 // Variable to temporarily store the timestamp
  string tempTwo;               // Secondary temp variable for nested getline 
  ifstream dataFile;            // File containing the data for the websites

  // Loading the file
  dataFile.open(m_fileName);
  while (getline(dataFile, temp, DELIMITER))
  {
    // Loading and storing the url
    tempURL = temp;
    
    // Next delimiter is a newline because this is the last datapoint of the file
    getline(dataFile, tempTwo, '\n');

    // Loading and storing the time
    tempTime = stoi(tempTwo);

    // Last char of the file is a newline, this is to bypass it
    if (dataFile.peek() == '\n')
    {
      dataFile.ignore(1,'\n');
    }

    // Create a new passenger with the stored information
    Visit(tempURL, tempTime);
    
  }
  dataFile.close();
}

