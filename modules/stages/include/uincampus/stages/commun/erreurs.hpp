#pragma once

#include "uincampus/erreurs.hpp"

namespace uin::stages {

// Erreurs métier du module Stages.
// Toutes dérivent de uin::ErreurUIN (noyau) : un seul `catch (const uin::ErreurUIN &)`
// suffit à les intercepter avec celles du noyau.
//
// Les doublons d'identifiant sont signalés par uin::ConflitDonnees (noyau) ;
// les erreurs de lecture/écriture de fichier par uin::ErreurFichier et uin::FormatInvalide.

/// Base des erreurs métier du module.
class ErreurStage : public uin::ErreurUIN {
  public:
    using uin::ErreurUIN::ErreurUIN;
};

/// Valeur incorrecte : champ vide, date mal formée, durée nulle...
class DonneeInvalide final : public ErreurStage {
  public:
    using ErreurStage::ErreurStage;
};

/// Référence à un objet inexistant (organisme, stage, enseignant...).
class EntiteIntrouvable final : public ErreurStage {
  public:
    using ErreurStage::ErreurStage;
};

/// Changement d'état d'un stage non autorisé.
class TransitionStageInterdite final : public ErreurStage {
  public:
    using ErreurStage::ErreurStage;
};

/// Conflit de planning : salle ou membre de jury déjà occupé.
class ConflitSoutenance final : public ErreurStage {
  public:
    using ErreurStage::ErreurStage;
};

/// Jury non conforme : rôle manquant, grade insuffisant, conflit d'intérêts.
class JuryInvalide final : public ErreurStage {
  public:
    using ErreurStage::ErreurStage;
};

/// Fichier de données modifié en dehors de l'application, corrompu ou non signé.
class IntegriteFichier final : public ErreurStage {
  public:
    using ErreurStage::ErreurStage;
};

} // namespace uin::stages
