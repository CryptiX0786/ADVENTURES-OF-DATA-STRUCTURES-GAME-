cmake_minimum_required(VERSION 3.14 FATAL_ERROR)

project(wx_cmake_fetchcontent_template LANGUAGES CXX)

include(FetchContent)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(wxBUILD_SHARED OFF)

message(STATUS "Fetching wxWidgets...")

FetchContent_Declare(
   wxWidgets
   GIT_REPOSITORY https://github.com/wxWidgets/wxWidgets.git
   GIT_SHALLOW ON
)
FetchContent_MakeAvailable(wxWidgets)

# Include directories
include_directories(src/core)
include_directories(src/stack)
include_directories(src/queue)
include_directories(src/linked_list)

set(SRCS 
    src/main.cpp 
    src/core/GameEngine.cpp 
    src/core/LevelLoader.cpp 
    src/core/LevelGenerator.cpp
)

set(HEADERS
    src/core/GameEngine.h
    src/core/GameState.h
    src/core/LevelLoader.h
    src/core/LevelGenerator.h
    src/stack/TimeStack.h
    src/queue/ActionQueue.h
    src/linked_list/BlockChain.h
    src/linked_list/ChainBlock.h
)

if(APPLE)
    # create bundle on apple compiles
    add_executable(main MACOSX_BUNDLE ${SRCS} ${HEADERS})

    # Set a custom plist file for the app bundle - needed for Mac OS Retina display
    set_target_properties(main PROPERTIES MACOSX_BUNDLE_INFO_PLIST ${CMAKE_CURRENT_SOURCE_DIR}/Info.plist)
elseif(WIN32)
    # the WIN32 is needed for Windows in order for it to look for WinMain
    # instead of the main function.
    add_executable(main WIN32 ${SRCS} ${HEADERS} main.exe.manifest resources.rc)
else()
    add_executable(main ${SRCS} ${HEADERS})
endif()

# Copy level files to the directory where the executable is
file(GLOB LEVEL_FILES "${CMAKE_CURRENT_SOURCE_DIR}/levels/*.txt")
file(COPY ${LEVEL_FILES} DESTINATION ${CMAKE_CURRENT_BINARY_DIR})


target_link_libraries(main PRIVATE wxcore wxnet)
