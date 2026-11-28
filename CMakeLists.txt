cmake_minimum_required(VERSION 4.2)
project(ed2_red_black_tree_cpp)

set(CMAKE_CXX_STANDARD 20)

# Unit tests executable
add_executable(RedBlackTreeTest
        include/Tree.h
        include/RedBlackTree.h
        include/Queue.h
        include/LinkedQueue.h
        src/RedBlackTreeTest.cpp
)

# Demo executable
add_executable(Main main.cpp
        include/Tree.h
        include/RedBlackTree.h
        include/Queue.h
        include/LinkedQueue.h
)