#include "oficina/patio.hpp"

#include <utility>

namespace oficina {

void Patio::estaciona(std::unique_ptr<Veiculo> veiculo) {
    if (veiculo) {
        push_back(std::move(veiculo));
    }
}

double Patio::custoTotalRevisao() const {
    double total = 0.0;
    for (const auto& v : *this) {
        total += v->custoRevisao();
    }
    return total;
}

}  // namespace oficina
