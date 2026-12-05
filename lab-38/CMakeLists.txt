add_executable(lab-38 main.cpp hashtable.cpp)

configure_file(
    ${CMAKE_CURRENT_SOURCE_DIR}/lab-37-data-3.txt
    lab-37-data-3.txt
    @ONLY
)
