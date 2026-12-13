#include "uincampus/ue.hpp"

#include <stdexcept>
#include <utility>

namespace uin {
namespace {

/// Mode par défaut unique, partagé par toutes les UE concernées.
const std::shared_ptr<const ModeEvaluation> &examenSeulParDefaut() {
    static const std::shared_ptr<const ModeEvaluation> mode = std::make_shared<const ExamenSeul>();

    return mode;
}

} // namespace

UE::UE(std::string code, std::string intitule, int credits, double coefficient,
       std::shared_ptr<const ModeEvaluation> evaluation)
    : code_{std::move(code)}, intitule_{std::move(intitule)}, credits_{credits},
      coefficient_{coefficient},
      evaluation_{evaluation ? std::move(evaluation) : examenSeulParDefaut()} {

    if (code_.empty()) {
        throw std::invalid_argument("UE : le code est obligatoire");
    }

    if (intitule_.empty()) {
        throw std::invalid_argument("UE : l'intitulé est obligatoire");
    }

    if (credits_ <= 0) {
        throw std::invalid_argument("UE : les crédits doivent être positifs");
    }

    if (!(coefficient_ > 0.0)) {
        throw std::invalid_argument("UE : le coefficient doit être positif");
    }
}

UE::UE(std::string code, std::string intitule, int credits)
    : UE(std::move(code), std::move(intitule), credits, static_cast<double>(credits), nullptr) {}

} // namespace uin
