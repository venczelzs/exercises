cmake_minimum_required(VERSION 3.16)

project(doubly-linked-list LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(unit-tests
  doubly_linked_list.hpp
  test_doubly_linked_list.cpp
)
