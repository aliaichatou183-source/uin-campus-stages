#include "uincampus/stages/commun/empreinte.hpp"

#include <array>
#include <cstdint>
#include <vector>

namespace uin::stages {

namespace {

using Octets = std::vector<std::uint8_t>;
using Empreinte = std::array<std::uint8_t, 32>;

constexpr std::array<std::uint32_t, 64> constantes{
    0x428a2f98, 0x71374491, 0xb5c0fbcf, 0xe9b5dba5, 0x3956c25b, 0x59f111f1, 0x923f82a4, 0xab1c5ed5,
    0xd807aa98, 0x12835b01, 0x243185be, 0x550c7dc3, 0x72be5d74, 0x80deb1fe, 0x9bdc06a7, 0xc19bf174,
    0xe49b69c1, 0xefbe4786, 0x0fc19dc6, 0x240ca1cc, 0x2de92c6f, 0x4a7484aa, 0x5cb0a9dc, 0x76f988da,
    0x983e5152, 0xa831c66d, 0xb00327c8, 0xbf597fc7, 0xc6e00bf3, 0xd5a79147, 0x06ca6351, 0x14292967,
    0x27b70a85, 0x2e1b2138, 0x4d2c6dfc, 0x53380d13, 0x650a7354, 0x766a0abb, 0x81c2c92e, 0x92722c85,
    0xa2bfe8a1, 0xa81a664b, 0xc24b8b70, 0xc76c51a3, 0xd192e819, 0xd6990624, 0xf40e3585, 0x106aa070,
    0x19a4c116, 0x1e376c08, 0x2748774c, 0x34b0bcb5, 0x391c0cb3, 0x4ed8aa4a, 0x5b9cca4f, 0x682e6ff3,
    0x748f82ee, 0x78a5636f, 0x84c87814, 0x8cc70208, 0x90befffa, 0xa4506ceb, 0xbef9a3f7, 0xc67178f2};

constexpr std::uint32_t tourner(std::uint32_t valeur, unsigned decalage) {
    return (valeur >> decalage) | (valeur << (32 - decalage));
}

Octets enOctets(std::string_view texte) {
    Octets octets;
    octets.reserve(texte.size());
    for (const char c : texte) {
        octets.push_back(static_cast<std::uint8_t>(c));
    }
    return octets;
}

Empreinte sha256(const Octets &donnees) {
    std::array<std::uint32_t, 8> h{0x6a09e667, 0xbb67ae85, 0x3c6ef372, 0xa54ff53a,
                                   0x510e527f, 0x9b05688c, 0x1f83d9ab, 0x5be0cd19};

    // Remplissage : un bit à 1, des zéros, puis la longueur en bits sur 8 octets.
    Octets message = donnees;
    message.push_back(0x80);
    while (message.size() % 64 != 56) {
        message.push_back(0);
    }
    const std::uint64_t longueurBits = static_cast<std::uint64_t>(donnees.size()) * 8;
    for (int decalage = 56; decalage >= 0; decalage -= 8) {
        message.push_back(static_cast<std::uint8_t>((longueurBits >> decalage) & 0xFF));
    }

    for (std::size_t bloc{0}; bloc < message.size(); bloc += 64) {
        std::array<std::uint32_t, 64> w{};
        for (std::size_t i{0}; i < 16; ++i) {
            const std::size_t p = bloc + i * 4;
            w[i] = (static_cast<std::uint32_t>(message[p]) << 24) |
                   (static_cast<std::uint32_t>(message[p + 1]) << 16) |
                   (static_cast<std::uint32_t>(message[p + 2]) << 8) |
                   static_cast<std::uint32_t>(message[p + 3]);
        }
        for (std::size_t i{16}; i < 64; ++i) {
            const std::uint32_t s0 =
                tourner(w[i - 15], 7) ^ tourner(w[i - 15], 18) ^ (w[i - 15] >> 3);
            const std::uint32_t s1 =
                tourner(w[i - 2], 17) ^ tourner(w[i - 2], 19) ^ (w[i - 2] >> 10);
            w[i] = w[i - 16] + s0 + w[i - 7] + s1;
        }

        auto [a, b, c, d, e, f, g, hh] = h;
        for (std::size_t i{0}; i < 64; ++i) {
            const std::uint32_t grandS1 = tourner(e, 6) ^ tourner(e, 11) ^ tourner(e, 25);
            const std::uint32_t choix = (e & f) ^ (~e & g);
            const std::uint32_t t1 = hh + grandS1 + choix + constantes[i] + w[i];
            const std::uint32_t grandS0 = tourner(a, 2) ^ tourner(a, 13) ^ tourner(a, 22);
            const std::uint32_t majorite = (a & b) ^ (a & c) ^ (b & c);
            const std::uint32_t t2 = grandS0 + majorite;
            hh = g;
            g = f;
            f = e;
            e = d + t1;
            d = c;
            c = b;
            b = a;
            a = t1 + t2;
        }
        h[0] += a;
        h[1] += b;
        h[2] += c;
        h[3] += d;
        h[4] += e;
        h[5] += f;
        h[6] += g;
        h[7] += hh;
    }

    Empreinte resultat{};
    for (std::size_t i{0}; i < 8; ++i) {
        for (std::size_t j{0}; j < 4; ++j) {
            resultat[i * 4 + j] = static_cast<std::uint8_t>((h[i] >> (24 - 8 * j)) & 0xFF);
        }
    }
    return resultat;
}

std::string enHexa(const Empreinte &empreinte) {
    constexpr std::string_view chiffres = "0123456789abcdef";
    std::string texte;
    texte.reserve(empreinte.size() * 2);
    for (const std::uint8_t octet : empreinte) {
        texte += chiffres[octet >> 4];
        texte += chiffres[octet & 0x0F];
    }
    return texte;
}

} // namespace

std::string sha256Hex(std::string_view donnees) {
    return enHexa(sha256(enOctets(donnees)));
}

std::string hmacSha256Hex(std::string_view cle, std::string_view message) {
    constexpr std::size_t tailleBloc = 64;

    Octets cleOctets = enOctets(cle);
    if (cleOctets.size() > tailleBloc) {
        const Empreinte reduite = sha256(cleOctets);
        cleOctets.assign(reduite.begin(), reduite.end());
    }
    cleOctets.resize(tailleBloc, 0);

    Octets interne;
    Octets externe;
    for (const std::uint8_t octet : cleOctets) {
        interne.push_back(static_cast<std::uint8_t>(octet ^ 0x36));
        externe.push_back(static_cast<std::uint8_t>(octet ^ 0x5c));
    }

    const Octets texte = enOctets(message);
    interne.insert(interne.end(), texte.begin(), texte.end());
    const Empreinte hachageInterne = sha256(interne);
    externe.insert(externe.end(), hachageInterne.begin(), hachageInterne.end());

    return enHexa(sha256(externe));
}

} // namespace uin::stages
