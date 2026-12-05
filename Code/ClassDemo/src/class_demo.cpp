//============================================================================
// Name        : class_demo.cpp
// Author      : 
// Version     :
// Copyright   : Your copyright notice
// Description : Hello World in C++, Ansi-style
//============================================================================

#include <iostream>

#include <math.h>
#include <stdio.h>

#include <iomanip>
#include <iostream>
#include <sstream>
#include <array>
#include <chrono>
#include <string>


/*
 * Class to decode ADS-B messages and extract the callsign
 */
class ADSBMessage {
public:

	// -- Attributes --
	std::array<unsigned char, 14> message;  // received ADS-B message
	std::chrono::system_clock::time_point timestamp; // timestamp of when the message was received
	std::string callsign = ""; // decoded callsign from the message

	// -- Constrructor --
   ADSBMessage(std::array<unsigned char, 14> message) {
	   printf("Create object \n");
	   timestamp = std::chrono::system_clock::now();
	  this->init(message, timestamp);
  }

   // -- Destructor --
   ~ADSBMessage() {
	   printf("Remove object \n");
  }

	//  -- Class operations --

   void init(std::array<unsigned char, 14> message,
            std::chrono::system_clock::time_point timestamp) {
	   this->message = message;
	    callsign = decode_callsign(message);
  }

   /*
    * Method to decode ADS-B Callsign data from received message
    *
    * DEMO ONLY - NOT IMPLEMENTED
    *
    */
   std::string decode_callsign(std::array<unsigned char, 14> message) {
     char callsign[9];

	  printf("decode_callsign() \n");

     return std::string(callsign);
   }

   // --------------------------------------------------------------------------------------------------------------------------------------
   /*
    *  Method to print the message in hex format and the timestamp of when it was received
    */
   void PrintMessage() {
     std::time_t time = std::chrono::system_clock::to_time_t(timestamp);
     std::cout << "0x" << this->HexString() << std::endl;
     std::cout << "Received "
               << std::put_time(std::localtime(&time), "%Y-%m-%d %H:%M:%S")
               << std::endl;
   }

   /*
    * Method to convert the message to a
    */
   std::string HexString() {
     std::stringstream hex_stream;
     for (int n = 0; n < 14; n++) {
       int byte = static_cast<int>(message[n]);
       hex_stream << std::hex << std::setw(2) << std::setfill('0') << byte;
     }
     return hex_stream.str();
   }

};


int main(int argc, char** argv) {

	// Create an instance of the ADSBMessage class with a sample message
     ADSBMessage *m1 = new ADSBMessage({0x8D,	 0x48, 0x40, 0xD6, 0x20, 0x2C, 0xC3, 0x71, 0xC3, 0x2C, 0xE0, 0x57, 0x60, 0x98} );

     // Print the message
     m1->PrintMessage();

     // Delete the instance of the ADSBMessage class
     delete(m1);

	return 0;
}

