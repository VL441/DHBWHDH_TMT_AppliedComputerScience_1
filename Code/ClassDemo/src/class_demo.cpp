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



class ADSBMessage {

public:

	// -- attributes --
	std::array<unsigned char, 14> message;
	std::string callsign = "";
	std::chrono::system_clock::time_point timestamp;

	// -- Constrructor --
   ADSBMessage(std::array<unsigned char, 14> message) {

	   timestamp = std::chrono::system_clock::now();
	  this->init(message, timestamp);
  }

	//  -- operations --

   void init(std::array<unsigned char, 14> message,
            std::chrono::system_clock::time_point timestamp) {
  }

   void PrintMessage() {
     std::time_t time = std::chrono::system_clock::to_time_t(timestamp);
     std::cout << "0x" << this->HexString() << std::endl;
     std::cout << "Received "
               << std::put_time(std::localtime(&time), "%Y-%m-%d %H:%M:%S")
               << std::endl;
   }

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
	printf("Arg count: %d \n", argc);
	printf("Arg pointer: %s \n", *argv);


	ADSBMessage msg({0x8D, 0xAB, 0xCD, 0xEF, 0x12, 0x34, 0x56, 0x78, 0x9A, 0xBC, 0xDE, 0xF0, 0x11, 0x22});
	msg.PrintMessage();

	char * wp = *argv;
    for (int i = 0; i < argc; i++) {
        printf("Arg %d = <%s> \n", i, wp++);
    }

	// Data d = {10};
	// printf("Data element:: %f \n", d.var1);

	return 0;
}

