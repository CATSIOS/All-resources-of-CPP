cmake_minimum_required(VERSION 3.10)
project(ChatRoom)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
enable_language(C)

# libuv 路径（请确认与你的实际路径一致）
set(LIBUV_ROOT_DIR "C:/Users/57615/source/repos/libuv")
set(LIBUV_INCLUDE_DIR "${LIBUV_ROOT_DIR}/include")
set(LIBUV_LIBRARY "${LIBUV_ROOT_DIR}/build/Release/libuv.lib")

include_directories(${CMAKE_CURRENT_SOURCE_DIR}/uWebSockets/src)
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/uWebSockets/uSockets/src)
include_directories(${LIBUV_INCLUDE_DIR})

add_executable(chat_server main.cpp)

# uSockets 源文件（使用 libuv 后端）
target_sources(chat_server PRIVATE
    uWebSockets/uSockets/src/bsd.c
    uWebSockets/uSockets/src/context.c
    uWebSockets/uSockets/src/loop.c
    uWebSockets/uSockets/src/socket.c
    uWebSockets/uSockets/src/udp.c
    uWebSockets/uSockets/src/quic.c
    uWebSockets/uSockets/src/eventing/libuv.c
)

target_compile_definitions(chat_server PRIVATE
    UWS_NO_ZLIB
    UWS_NO_SSL
    LIBUS_USE_LIBUV
    LIBUS_NO_SSL
    _CRT_SECURE_NO_WARNINGS
)

target_link_libraries(chat_server
    ${LIBUV_LIBRARY}
    ws2_32
    iphlpapi
    userenv
    psapi
    advapi32
    dbghelp
)