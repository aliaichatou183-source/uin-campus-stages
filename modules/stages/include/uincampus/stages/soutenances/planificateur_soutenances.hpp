#pragma once

#include "uincampus/stages/soutenances/salle.hpp"
#include "uincampus/stages/soutenances/soutenance.hpp"

#include <map>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace uin::stages {

// [Membre 3] Agenda des soutenances et registre des salles.
// Invariants : identifiants de salle uniques et noms de salle uniques ; identifiants de
// soutenance uniques ; au plus une soutenance par stage ; toute soutenance a lieu dans une
// salle déclarée ; aucune salle n'est occupée par deux soutenances en même temps ; aucun
// enseignant n'est dans deux jurys en même temps.
class PlanificateurSoutenances {
  public:
    // ---- Salles ----

    /// Déclare une nouvelle salle ; l'identifiant (SAL-001, SAL-002...) est généré par le système.
    /// @throws DonneeInvalide si le nom est vide ; uin::ConflitDonnees si une salle porte déjà ce
    /// nom.
    /// @return l'identifiant attribué.
    Identifiant declarerSalle(std::string nom);

    /// Ajoute une salle dont l'identifiant est déjà connu (rechargement depuis un fichier).
    /// @throws uin::ConflitDonnees si l'identifiant ou le nom existe déjà.
    void ajouterSalle(Salle salle);

    [[nodiscard]] bool salleConnue(std::string_view idSalle) const;

    /// Salles déclarées, classées par identifiant.
    [[nodiscard]] const std::map<Identifiant, Salle, std::less<>> &salles() const noexcept {
        return salles_;
    }

    /// Salles sans soutenance qui recoupe le créneau donné, classées par identifiant.
    [[nodiscard]] std::vector<Salle> sallesDisponibles(const Date &date, const Heure &heureDebut,
                                                       unsigned dureeMinutes) const;

    // ---- Soutenances ----

    /// Prochain identifiant de soutenance qui serait attribué (SOUT-001, SOUT-002...).
    [[nodiscard]] Identifiant prochainIdSoutenance() const;

    /// Garantie forte : l'agenda n'est pas modifié en cas d'erreur.
    /// @throws ConflitDonnees si l'identifiant ou le stage est déjà planifié.
    /// @throws DonneeInvalide si la salle n'est pas déclarée.
    /// @throws ConflitSoutenance si la salle ou un membre du jury est déjà occupé.
    void planifier(const Soutenance &soutenance);

    /// @throws EntiteIntrouvable si l'identifiant est inconnu.
    void annuler(std::string_view idSoutenance);

    [[nodiscard]] const std::vector<Soutenance> &soutenances() const noexcept {
        return soutenances_;
    }

    [[nodiscard]] std::optional<Soutenance> chercher(std::string_view idSoutenance) const;
    [[nodiscard]] std::optional<Soutenance> soutenanceDuStage(std::string_view idStage) const;

    /// Soutenances d'une salle, triées par date puis heure.
    [[nodiscard]] std::vector<Soutenance> agendaSalle(std::string_view idSalle) const;

    /// Soutenances où un enseignant siège (quel que soit son rôle), triées par date puis heure.
    [[nodiscard]] std::vector<Soutenance> agendaMembre(std::string_view codeEnseignant) const;

    /// Vrai si aucune soutenance déjà planifiée n'occupe la même salle au même moment.
    [[nodiscard]] bool salleDisponible(const Soutenance &candidate) const;

    /// Vrai si aucun membre du jury candidat ne siège déjà ailleurs au même moment.
    [[nodiscard]] bool juryDisponible(const Soutenance &candidate) const;

  private:
    std::map<Identifiant, Salle, std::less<>> salles_;
    std::vector<Soutenance> soutenances_;
};

} // namespace uin::stages
