#include <iomanip>
#include <iostream>
#include <memory>

#include "oficina/caminhao.hpp"
#include "oficina/carro.hpp"
#include "oficina/contrato.hpp"
#include "oficina/moto.hpp"
#include "oficina/patio.hpp"
#include "oficina/revisavel.hpp"

namespace {

int totalVivos() {
    return oficina::Carro::vivos() + oficina::Moto::vivos() +
           oficina::Caminhao::vivos();
}

int totalCriados() {
    return oficina::Carro::criados() + oficina::Moto::criados() +
           oficina::Caminhao::criados();
}

void mostraContadores(const char* rotulo) {
    std::cout << rotulo << ": carros=" << oficina::Carro::vivos()
              << " motos=" << oficina::Moto::vivos()
              << " caminhoes=" << oficina::Caminhao::vivos()
              << " vivos=" << totalVivos() << " criados=" << totalCriados()
              << "\n";
}

}  // namespace

int main() {
    using namespace oficina;

    std::cout << "=== 1. o acervo polimorfico ===\n";
    {
        Patio patio;
        patio.estaciona(std::make_unique<Carro>("ABC-1234", 2020, 150, "flex"));
        patio.estaciona(std::make_unique<Moto>("MOT-0001", 2022, 160));
        patio.estaciona(std::make_unique<Caminhao>("CAM-7777", 2015, 8000));

        for (const auto& v : patio) {
            std::cout << "  " << v->ficha() << "\n";
        }
        std::cout << "  veiculos no patio: " << patio.size()
                  << " | revisao de todos: R$ " << std::fixed
                  << std::setprecision(2) << patio.custoTotalRevisao() << "\n";
    }

    std::cout << "\n=== 2. os operadores ===\n";
    {
        Carro carro("DEF-5678", 2018, 110, "alcool");
        std::cout << "  " << carro << "\n";

        carro += 8000;
        carro += 2500;
        std::cout << "  depois de rodar 10500 km: " << carro << "\n";

        Revisavel& contrato = carro;
        std::cout << "  precisa de revisao? "
                  << (contrato.precisaRevisao() ? "sim" : "nao") << "\n";
        contrato.registrarRevisao();
        std::cout << "  apos revisao: " << carro << "\n";
    }

    std::cout << "\n=== 3. os contadores ===\n";
    {
        Carro carro("GHI-1111", 2021, 90, "gasolina");
        Moto moto("MOT-0002", 2019, 300);
        Caminhao caminhao("CAM-8888", 2012, 12000);
        mostraContadores("dentro do escopo");
    }
    mostraContadores("depois do escopo");

    std::cout << "vivos=" << totalVivos() << "\n";
    return 0;
}