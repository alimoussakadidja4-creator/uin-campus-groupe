add_executable(uin-campus main.cpp)

target_link_libraries(uin-campus PRIVATE uin::core uincampus_options)

install(TARGETS uin-campus RUNTIME DESTINATION bin)

add_executable(test-parc-informatique test_parc_informatique.cpp)

target_link_libraries(test-parc-informatique
    PRIVATE uin::core uincampus_options
)

add_executable(test-laboratoire test_laboratoire.cpp)

target_link_libraries(test-laboratoire
    PRIVATE uin::core uincampus_options
)
add_executable(test-incidents test_incidents.cpp)

target_link_libraries(test-incidents
    PRIVATE uin::core uincampus_options
)
