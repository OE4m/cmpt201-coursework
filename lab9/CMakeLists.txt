cmake_minimum_required(VERSION 3.22)

project(
  NetworkExcersise
  VERSION 1.0
  DESCRIPTION "This is for lab9."
  LANGUAGES C)

find_package(Threads REQUIRED)

add_executable(server server.c)
target_link_libraries(server PRIVATE Threads::Threads)

add_executable(client client.c)
