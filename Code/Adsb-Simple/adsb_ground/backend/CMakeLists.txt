cmake_minimum_required(VERSION 3.10)
project(ads-boost VERSION 0.1 DESCRIPTION "Decoder for ADS-B")
set(CMAKE_C_COMPILER "cpp")
set(CMAKE_CXX_COMPILER "g++")
set (CMAKE_CXX_STANDARD 20)

# -- CROSSBUILD TEST (DEMO ONLY. not working!!)
#set(CMAKE_CXX_COMPILER "aarch64-linux-gnu-g++")
#set (CMAKE_CXX_STANDARD 20)

add_library(ads_boost STATIC
src/adsb_message.cpp
src/contact.cpp
src/webserver.cpp
src/sdr_handler.cpp
src/demodulator.cpp)

#add_dependencies(ads_boost )
target_compile_options(ads_boost PUBLIC -I../include -v -g -Wall -pedantic)
target_link_directories(ads_boost PUBLIC ./src /usr/local/lib)


add_executable(ads-boost ./src/ads-boost.cpp)
target_compile_options(ads-boost PUBLIC -g -Wall -pedantic)
target_link_libraries(ads-boost PUBLIC ads_boost z rtlsdr m pthread stdc++ ${USOCKETS_OBJECT_FILES}
)

add_executable(test_runner ./test/test.cpp 
./src/adsb_message_test.cpp
./src/demodulator_test.cpp
./src/contact_test.cpp
./src/sdr_handler_test.cpp)
target_include_directories(test_runner PUBLIC ./src ./)
#add_dependencies(test_runner uWebSockets)
target_link_libraries(test_runner ${USOCKETS_OBJECT_FILES} z gtest pthread ads_boost rtlsdr m stdc++)
INSTALL(TARGETS test_runner DESTINATION test/bin COMPONENT tests)  
#
