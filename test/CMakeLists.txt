# You may need to change the test source file extension here.
add_executable(${PROJECT_NAME}_test ${PROJECT_NAME}_test.cpp)
target_link_libraries(${PROJECT_NAME}_test ${PROJECT_NAME} gtest)

# Add the test to CTest
add_test(NAME Test COMMAND ${PROJECT_NAME}_test)
