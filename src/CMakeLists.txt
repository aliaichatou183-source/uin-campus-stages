# Génération du fichier de configuration
configure_file(
    config.hpp.in
    ${CMAKE_CURRENT_BINARY_DIR}/generated/uincampus/config.hpp
    @ONLY
)

# Bibliothèque principale
add_library(uincampus_core
    version.cpp
    regles.cpp
    saisie.cpp
    calculs.cpp
    note.cpp
    ue.cpp
    etudiant.cpp
    promotion.cpp
    matricule.cpp
    personne.cpp
    enseignant.cpp
    administratif.cpp
    evaluation.cpp
    semestre.cpp
    persistence.cpp
)

# Alias public
add_library(uin::core ALIAS uincampus_core)

target_precompile_headers(uincampus_core PRIVATE
    <format>
    <print>
    <string>
    <string_view>
    <vector>
)

# Répertoires des en-têtes
target_include_directories(uincampus_core
    PUBLIC
        ${PROJECT_SOURCE_DIR}/include
    PRIVATE
        ${CMAKE_CURRENT_BINARY_DIR}/generated
)

# Standard C++ nécessaire aux utilisateurs de la bibliothèque
target_compile_features(uincampus_core PUBLIC cxx_std_23)

# Options et dépendance JSON
target_link_libraries(uincampus_core
    PRIVATE
        uincampus_options
        nlohmann_json::nlohmann_json
)
