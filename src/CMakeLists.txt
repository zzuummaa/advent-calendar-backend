set(SOURCES
    config.cpp
    main.cpp
    time_utils.cpp
    store/file_store.cpp
    store/images.cpp
    transport/routes.cpp
)

add_executable(advserver ${SOURCES})
target_link_libraries(advserver PRIVATE nlohmann_json Threads::Threads httplib)
target_include_directories(advserver PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
