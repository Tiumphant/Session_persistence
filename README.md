# Session Context Persistence Module in C++

This project implements saveSessionContext() and loadSessionContext() functions in C++ to persist session keys and frame counters into non volatile storage using a binary file approach.
This simulates embedded device session persistence such as LoRaWAN or secure protocol stacks where counters and keys must survive reboot.

## Task Objective

Implement session persistence for secure session context.
Store network session keys and frame counters.
Reload them correctly after restart.
Validate correctness using Google Test.

## Architecture Overview

Application Layer calls SessionStorage API.
SessionStorage converts SessionContext struct into binary format.
Binary serializer writes key sizes, key bytes, and frame counters.
Data is stored in persistent file session.bin.
On startup loadSessionContext reads file and reconstructs structure.
Unit test validates stored and loaded values match.

## Project Structure

include/SessionContext.h contains struct and class declaration.
src/SessionContext.cpp contains save and load implementation.
tests/test_session.cpp contains Google Test unit tests.
CMakeLists.txt contains build configuration.
build directory contains compiled output.

## Data Format Stored

nwkSKeySize 4 bytes.
nwkSKey raw bytes.
appSKeySize 4 bytes.
appSKey raw bytes.
fCntUp 4 bytes.
fCntDown 4 bytes.

## Why This Task Is Important

Frame counters must not reset or network packets will be rejected.
Session keys must persist to avoid rejoin procedure.
Persistence prevents replay attacks and counter mismatch.
File storage simulates flash or EEPROM in embedded systems.

## How saveSessionContext Works

Open file in binary write mode.
Write key sizes.
Write key byte arrays.
Write frame counters.
Close file.
Return success status.

## How loadSessionContext Works

Open file in binary read mode.
Read key sizes.
Resize vectors.
Read key bytes.
Read frame counters.
Close file.
Return success status.

## Setup In WSL Ubuntu Step By Step

Open WSL terminal.
Go to home directory using cd ~
Create project folders using mkdir -p session_persistence/src session_persistence/include session_persistence/tests session_persistence/build
Open folder in VS Code using code session_persistence
Create all source header and test files.

## Install Dependencies

Run sudo apt update
Run sudo apt install build-essential cmake libgtest-dev

Build Google Test libraries:
cd /usr/src/gtest
sudo cmake .
sudo make
sudo cp lib/*.a /usr/lib

## Build Project

Go to project root.
cd build
cmake ..
make

## Run Tests

Execute:
./test_session

Expected output shows all tests passed.

## Google Test Flow

Test creates sample session context.
Calls saveSessionContext.
Calls loadSessionContext.
Compares keys and counters.
Test passes if values match.

## Expected Errors And Fix

### undefined reference to main
Cause: gtest_main not linked.
Fix: link GTest::gtest_main in CMakeLists.txt target_link_libraries.

### gtest not found
Cause: library not installed.
Fix: install libgtest-dev and build static libs from /usr/src/gtest.

### permission denied when copying gtest libs
Cause: missing sudo.
Fix: run copy command with sudo.

### No such file or directory when cd into project
Cause: wrong path.
Fix: run cd ~ then ls and verify folder name.

### cannot open session.bin
Cause: wrong relative path or missing write permission.
Fix: use correct path or run inside project directory.

### vector resize crash
Cause: corrupted file or wrong size read.
Fix: delete session.bin and rerun test.

## Clean Build Steps

Delete build folder using rm -rf build
Create again mkdir build
Run cmake and make again.

## Possible Extensions

Add CRC check for file integrity.
Add encryption for stored keys.
Replace file storage with flash driver.
Add thread safety using mutex.
Add version field to storage format.

## Summary

This module demonstrates binary serialization, persistence design, unit testing, and clean layered architecture in C++ suitable for embedded and protocol stack development.
