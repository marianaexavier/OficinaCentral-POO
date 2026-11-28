#pragma once

#include <memory>
#include <vector>

#include "oficina/veiculo.hpp"

namespace oficina {

// O patio e FEITO COM um vector de veiculos, mas NAO E um vector (R9).
// Heranca privada: ninguem de fora pode inserir no meio, apagar ou trocar
// veiculos. So se estaciona (no fim) e se consulta.
class Patio : private std::vector<std::unique_ptr<Veiculo>> {
    using Base = std::vector<std::unique_ptr<Veiculo>>;

public:
    // Reexposto de proposito: so consulta.
    using Base::empty;
    using Base::size;

    // Nao reexposto: push_back, emplace_back, insert, erase, clear, operator[],
    // swap, resize... Entrada so por estaciona().
    void estaciona(std::unique_ptr<Veiculo> veiculo);

    // Iteracao somente leitura.
    auto begin() const { return Base::cbegin(); }
    auto end() const { return Base::cend(); }

    double custoTotalRevisao() const;
};

}  // namespace oficina
