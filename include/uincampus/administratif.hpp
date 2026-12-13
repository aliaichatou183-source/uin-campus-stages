#pragma once

#include "uincampus/personne.hpp"

#include <string>
#include <string_view>

namespace uin {

class Administratif final : public Personne {
  public:
    Administratif(EtatCivil etatCivil, std::string service, std::string fonction);

    [[nodiscard]] std::string_view statut() const override {
        return "Personnel administratif";
    }

    [[nodiscard]] const std::string &service() const {
        return service_;
    }

    [[nodiscard]] const std::string &fonction() const {
        return fonction_;
    }

  private:
    std::string service_;
    std::string fonction_;
};

} // namespace uin
