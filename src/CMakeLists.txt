set(SOURCES
    config.cpp
    time_utils.cpp
    store/file_store.cpp
    store/images.cpp
    transport/routes.cpp
)

add_library(libadvserver STATIC ${SOURCES})
target_link_libraries(libadvserver PUBLIC nlohmann_json Threads::Threads httplib)
target_include_directories(libadvserver PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

add_executable(advserver main.cpp)
target_link_libraries(advserver libadvserver)
