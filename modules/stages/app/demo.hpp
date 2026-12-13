#pragma once

#include "uincampus/stages/services/gestion_stages.hpp"

// Jeu de données fictif pour essayer l'application sans rien saisir.
// Les noms et matricules sont inventés : aucune donnée personnelle réelle.
namespace uin::stages::app {

/// Remplit `gestion` (supposée vide) avec des enseignants, étudiants, organismes, conventions,
/// stages à divers états et une soutenance.
void remplirDemonstration(GestionStages &gestion);

} // namespace uin::stages::app
