
#include "uincampus/promotion.hpp"
#include "uincampus/calculs.hpp"
#include "uincampus/erreurs.hpp"

#include <algorithm>
#include <format>
#include <stdexcept>
#include <type_traits>
#include <utility>

namespace uin {

// Vérification des déplacements sans exception.
static_assert(std::is_nothrow_move_constructible_v<Note>);
static_assert(std::is_nothrow_move_constructible_v<UE>);
static_assert(std::is_nothrow_move_constructible_v<Etudiant>);
static_assert(std::is_nothrow_move_assignable_v<Etudiant>);

Promotion::Promotion(std::string nom) : nom_{std::move(nom)} {
    if (nom_.empty()) {
        throw std::invalid_argument("Promotion : le nom est obligatoire");
    }
}

void Promotion::inscrire(Etudiant etudiant) {
    if (etudiants_.size() >= effectifMax) {
        throw CapaciteAtteinte{
            std::format("{} : effectif maximal atteint ({} étudiants)", nom_, effectifMax)};
    }

    if (estInscrit(etudiant.matricule().texte())) {
        throw ConflitDonnees{
            std::format("Le matricule {} est déjà inscrit en {}", etudiant.matricule(), nom_)};
    }
    etudiants_.push_back(std::move(etudiant));
}

bool Promotion::estInscrit(std::string_view matricule) const {
    return chercher(matricule) != nullptr;
}

const Etudiant *Promotion::chercher(std::string_view matricule) const {
    for (const Etudiant &e : etudiants_) {
        if (e.matricule() == matricule) {
            return &e;
        }
    }

    return nullptr;
}

Etudiant Promotion::retirer(std::string_view matricule) {
    for (auto it = etudiants_.begin(); it != etudiants_.end(); ++it) {

        if (it->matricule() == matricule) {
            Etudiant retire = std::move(*it);

            etudiants_.erase(it);

            return retire;
        }
    }

    throw std::out_of_range(std::format("Aucun étudiant de matricule {} en {}", matricule, nom_));
}

auto Promotion::classement() const -> std::vector<LigneClassement> {
    std::vector<const Etudiant *> tries;
    tries.reserve(etudiants_.size());

    // 1. Récupérer les étudiants qui possèdent des résultats.
    for (const Etudiant &e : etudiants_) {
        if (e.aDesResultats()) {
            tries.push_back(&e);
        }
    }

    // 2. Trier les étudiants par moyenne décroissante.
    std::ranges::stable_sort(
        tries, [](const Etudiant *a, const Etudiant *b) { return a->moyenne() > b->moyenne(); });

    // 3. Construire les lignes du classement.
    std::vector<LigneClassement> lignes;
    lignes.reserve(tries.size());

    for (std::size_t i{0}; i < tries.size(); ++i) {
        const bool exAequo =
            i > 0 && arrondir(tries[i]->moyenne()) == arrondir(tries[i - 1]->moyenne());

        const int rang = exAequo ? lignes.back().rang : static_cast<int>(i) + 1;

        lignes.push_back(LigneClassement{.rang = rang, .etudiant = tries[i]});
    }

    return lignes;
}

} // namespace uin
