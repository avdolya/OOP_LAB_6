cmake_minimum_required(VERSION 3.10)
project(laba_6)


set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)


include(FetchContent)
FetchContent_Declare(
  googletest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG v1.15.2
)
FetchContent_MakeAvailable(googletest)


add_executable(laba_6 
    main.cpp
    src/editor.cpp
    src/npc.cpp
    src/factory.cpp
    src/observer.cpp
    src/visitor.cpp
    src/princess.cpp
    src/dragon.cpp
    src/knight.cpp
)

add_executable(tests 
  tests/tests.cpp
  src/editor.cpp
  src/npc.cpp
  src/factory.cpp
  src/observer.cpp
  src/visitor.cpp
  src/princess.cpp
  src/dragon.cpp
  src/knight.cpp
)

target_link_libraries(tests gtest_main)