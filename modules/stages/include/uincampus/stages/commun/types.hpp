#pragma once

#include "uincampus/matricule.hpp"

#include <string>

namespace uin::stages {

// Identifiants du module (organisme, offre, convention, stage, soutenance...).
using Identifiant = std::string;

// Les étudiants sont identifiés par le matricule du noyau UIN-Campus (pas de doublon de type).
using MatriculeEtudiant = uin::Matricule;

// Le noyau ne donne pas d'identifiant aux enseignants : le module utilise un code
// (ex. « ENS-001 ») déclaré dans GestionStages::enregistrerEnseignant.
using CodeEnseignant = std::string;

} // namespace uin::stages
