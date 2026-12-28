add_library(uincampus_parc
    src/poste.cpp
    src/laboratoire.cpp
    src/creneau.cpp
    src/depot_csv.cpp
    src/reservation.cpp
    src/reservation_poste.cpp
    src/reservation_laboratoire.cpp
    src/parc_informatique.cpp
    src/incident.cpp
    src/gestion_incidents.cpp
)

add_library(uin::parc ALIAS uincampus_parc)

target_include_directories(uincampus_parc
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_compile_features(uincampus_parc PUBLIC cxx_std_23)

target_link_libraries(uincampus_parc
    PUBLIC
        uin::core
        uincampus_options
)
