cmake_minimum_required(VERSION 3.10)
project(my_app)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Поиск Boost
find_package(Boost REQUIRED COMPONENTS system thread)

# Включение WebSocket++
include_directories(third_party/websocketpp)

# Создание исполняемого файла
add_executable(my_app 
    src/main.cpp
    src/websocket_server.cpp
)

# Линковка с Boost
target_link_libraries(my_app 
    PRIVATE 
    Boost::system 
    Boost::thread
    pthread
)

# Для Linux добавляем pthread явно
if(UNIX AND NOT APPLE)
    target_link_libraries(my_app PRIVATE pthread)
endif()
