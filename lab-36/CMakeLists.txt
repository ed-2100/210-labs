add_executable(lab-36 main.cpp IntBinaryTree.cpp)

configure_file(
    ${CMAKE_CURRENT_SOURCE_DIR}/codes.txt
    codes.txt
    @ONLY
)
