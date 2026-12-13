#pragma once

#include "uincampus/administratif.hpp"
#include "uincampus/enseignant.hpp"
#include "uincampus/matricule.hpp"
#include "uincampus/promotion.hpp"
#include "uincampus/semestre.hpp"

#include <filesystem>

namespace uin {

inline constexpr int versionFormat = 1;

struct DonneesUIN {
    Semestre semestre;
    Promotion promotion;
    Enseignant responsable;
    Administratif agent;
    Matricule::Generateur generateur;
};

void sauvegarder(const std::filesystem::path &chemin, const DonneesUIN &donnees);

DonneesUIN charger(const std::filesystem::path &chemin);

void exporterNotesCsv(const std::filesystem::path &chemin, const DonneesUIN &donnees);

} // namespace uin
