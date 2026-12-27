#include "uincampus/stages/soutenances/salle.hpp"
#include "uincampus/stages/commun/validation.hpp"
#include <utility>

namespace uin::stages {

Salle::Salle(Identifiant id, std::string nom) : id_{std::move(id)}, nom_{std::move(nom)} {

  exigerNonVide(id_, "L'identifiant de la salle");
  exigerNonVide(nom_, "Le nom de la salle");
  }
  
  } // namespace uin::stages
