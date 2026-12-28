# APPLICATION PRINCIPALE UIN-CAMPUS

add_executable(uin-campus
    main.cpp
)

target_link_libraries(uin-campus
    PRIVATE
        uin::core
        uin::parc
        uincampus_options
)

install(TARGETS uin-campus RUNTIME DESTINATION bin)


# APPLICATION DE GESTION DU PARC INFORMATIQUE

add_executable(uin-parc
    parc_main.cpp
)

target_link_libraries(uin-parc
    PRIVATE
        uin::core
        uin::parc
        uincampus_options
)

install(TARGETS uin-parc RUNTIME DESTINATION bin)


# TESTS AUTOMATISES

if(BUILD_TESTING)

    function(ajouter_test nom fichier)
        add_executable(${nom} ${fichier})

        target_link_libraries(${nom}
            PRIVATE
                uin::core
                uin::parc
                uincampus_options
        )

        add_test(NAME ${nom} COMMAND ${nom})
    endfunction()

    ajouter_test(test-parc-informatique test_parc_informatique.cpp)
    ajouter_test(test-laboratoire test_laboratoire.cpp)
    ajouter_test(test-incidents test_incidents.cpp)
    ajouter_test(test-depot-csv test_depot_csv.cpp)
    ajouter_test(test-reservations-csv test_reservations_csv.cpp)
    ajouter_test(test-incidents-csv test_incidents_csv.cpp)
    ajouter_test(test-poste test_poste.cpp)
    ajouter_test(test-creneau test_creneau.cpp)

endif()
