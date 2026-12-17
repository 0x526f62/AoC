cmake_minimum_required(VERSION 3.12)
project(MyAoC2015Project)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Make Ninja the build system
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Add the include directories if needed
# include_directories(include)

include_directories("C:\\Program/ Files\\Microsoft/ Visual/ Studio\\2022\\Community\\VC\\Tools\\Llvm\\lib\\clang\\16\\include")
# collect a list of cpp files and add executables to the project for each one
file(GLOB CPP_FILES "*.cpp")
foreach(CPP_FILE ${CPP_FILES})
    get_filename_component(EXECUTABLE_NAME ${CPP_FILE} NAME_WE)
    add_executable(${EXECUTABLE_NAME} ${CPP_FILE})
# Optional to copy to a different location
    # add_custom_command(TARGET ${EXECUTABLE_NAME} POST_BUILD COMMAND ${CMAKE_COMMAND} -E copy_if_different $<TARGET_FILE:${EXECUTABLE_NAME}> ${CMAKE_SOURCE_DIR}/)   
endforeach()



# Optionally, you can link any libraries or dependencies to your executables.
# For example, if you have a library called mylib, you can link it like this:
# target_link_libraries(app1 mylib)
#find_package(Threads REQUIRED)
#find_package(OpenSSL REQUIRED)

#target_link_libraries(Day04 ${OPENSSL_LIBRARIES})
#target_link_libraries(Day04copout ${OPENSSL_LIBRARIES})

# Add the tests for the project
#enable_testing()
#add_test(NAME CommonTests COMMAND "CommonTests" WORKING_DIRECTORY ${CMAKE_SOURCE_DIR})