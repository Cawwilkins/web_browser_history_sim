/**********************************************************************
** File:      NavigationEntry.cpp
** Project:   CMSC 202 Project 5, Fall 2024
** Author:    Christian Wilkins
** Date:      12/1/2024
** Section:   11
** E-mail:    cwilkin2@umbc.edu
**
** This file contains the function definitions for the
** NavigationEntry classes. This file contains the constructor,
** overloaded constructor, accessors and mutators, IsEmpty (for
** confirming if the url is empty), and overloaded insertion operator
** (for outputing details of the url).
**
**
***********************************************************************/


#include <cstdlib>
#include <iomanip>
#include <string>
#include <chrono>
#include <iostream>
#include "NavigationEntry.h"

using namespace std;


// NavigationEntry - Default Constructor
// Creates a new NavigationEntry
NavigationEntry::NavigationEntry()
{
  // Setting member variables to default values
  m_url = "null";
  m_timeStamp = 0;
}


// NavigationEntry - Overloaded constructor
// Creates a new NavigationEntry with a string and an int timestamp
NavigationEntry::NavigationEntry(const string& url, const int& timestamp)
{  
  // Setting member variables to provided parameters
  m_url = url;

  // Checking if the URL is empty
  if(IsEmpty())
  {
    // Loop for input validation
    while(IsEmpty())
    {
      cout << "Invalid URL, please try again: " << endl;
      getline(cin, m_url);
    }
  }
  m_timeStamp = timestamp;
}


// GetURL
// Returns m_url
string NavigationEntry::GetURL() const
{
  return m_url;
}


// GetTimeStamp
// Returns m_timeStamp
int NavigationEntry::GetTimeStamp() const
{
  return m_timeStamp;
}


// SetURL
// Updates m_url
void NavigationEntry::SetURL(const string& url)
{
  m_url = url;
}


// SetTimeStamp
// Updates m_timeStamp
void NavigationEntry::SetTimeStamp(const int& time)
{
  m_timeStamp = time;
}


// IsEmpty
// Checks if if m_url is empty
bool NavigationEntry::IsEmpty() const
{
  // If the url has a size of 0 it is empty so return true
  if (m_url.size() == 0)
  {
    return true;
  }

  // Otherwise, it is not empty so return false
  return false;
}


// Overloaded <<
// Prints the details of a navigation entry
ostream& operator<<(ostream& output, NavigationEntry& navEntry)
{
  // Output the url and timestamp of a Navigation Entry
  output << "URL:" << navEntry.GetURL() << " Visited On: " << navEntry.DisplayTimeStamp(navEntry.GetTimeStamp()) << endl;

  return output;
}

  
