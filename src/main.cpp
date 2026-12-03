#include <iomanip>
#include <iostream>
#include <memory>
#include <string>
#include <type_traits>
#include <variant>

#include "oficina/caminhao.hpp"
#include "oficina/carro.hpp"
#include "oficina/contrato.hpp"
#include "oficina/erro.hpp"
#include "oficina/historico.hpp"
#include "oficina/moto.hpp"
#include "oficina/patio.hpp"
#include "oficina/revisavel.hpp"

namespace {

int totalVivos() {
    return oficina::Carro::vivos + oficina::Moto::vivos +
           oficina::Caminhao::vivos;
}

int totalCriados() {
    return oficina::Carro::criados + oficina::Moto::criados +
           oficina::Caminhao::criados;
}

void mostraContadores(const char* rotulo) {
    std::cout << rotulo << ": carros=" << oficina::Carro::vivos
              << " motos=" << oficina::Moto::vivos
              << " caminhoes=" << oficina::Caminhao::vivos
              << " vivos=" << totalVivos() << " criados=" << totalCriados()
              << "\n";
}

void mostraCadastro(std::string_view linha) {
    auto r = oficina::interpretar_cadastro(linha);
    if (const auto* v = std::get_if<std::unique_ptr<oficina::Veiculo>>(&r)) {
        std::cout << "  ok       : " << **v << "\n";
    } else {
        std::cout << "  recusado : " << oficina::descrever(std::get<oficina::recusa>(r))
                  << "  <- \"" << linha << "\"\n";
    }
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

    std::cout << "\n=== 4. os templates ===\n";
    {
        // T1: um template, dois T, dois tipos sem parentesco.
        historico_de_custos custos;
        custos.registrar(375.0);
        custos.registrar(112.0);
        custos.registrar(700.0);
        historico_de_ocorrencias ocorrencias;
        ocorrencias.registrar("freio trocado");
        ocorrencias.registrar("oleo e filtro");

        std::cout << "  custos      : " << custos.resumo() << " | ultimo "
                  << custos.ultimo().value_or(0.0) << "\n";
        std::cout << "  ocorrencias : " << ocorrencias.resumo() << " | ultima "
                  << ocorrencias.ultimo().value_or("") << "\n";
        std::cout << "  sao o mesmo tipo? "
                  << (std::is_same_v<historico_de_custos, historico_de_ocorrencias> ? "sim" : "nao")
                  << "\n";

        // T4: um contador por tipo.
        Carro c1("AAA-0001", 2020, 100, "flex");
        Carro c2("AAA-0002", 2021, 120, "gasolina");
        Moto m1("MOT-0003", 2022, 250);
        std::cout << "  CRTP: Carro vivos=" << Carro::vivos << " criados=" << Carro::criados
                  << " | Moto vivos=" << Moto::vivos << " criados=" << Moto::criados
                  << " | Caminhao vivos=" << Caminhao::vivos << " criados=" << Caminhao::criados
                  << "\n";
    }

    std::cout << "\n=== 5. os erros ===\n";
    {
        std::cout << " variant (E3): uma entrada boa, varias recusadas\n";
        mostraCadastro("carro;ABC-1234;2020;150;flex");
        mostraCadastro("");
        mostraCadastro("bicicleta;ABC-1234;2020;150");
        mostraCadastro("moto;ab-12;2022;160");
        mostraCadastro("moto;MOT-0001;1900;160");
        mostraCadastro("caminhao;CAM-7777;2015");

        std::cout << " optional (E2): ausencia e resposta\n";
        Historico<double> vazio;
        std::cout << "  ultimo de historico vazio: "
                  << (vazio.ultimo().has_value() ? "tem valor" : "nullopt") << "\n";
        const auto arq = ler_primeira_linha("/nao/existe/cadastro.txt");
        std::cout << "  ler_primeira_linha(arquivo ausente): "
                  << (arq.has_value() ? "tem valor" : "nullopt") << "\n";

        std::cout << " o par (E4): a MESMA entrada ruim, duas promessas\n";
        const std::string_view ruim = "moto;ab-12;2022;160";
        {
            auto r = interpretar_cadastro(ruim);
            std::cout << "  interpretar_cadastro -> responde: "
                      << (std::holds_alternative<recusa>(r) ? descrever(std::get<recusa>(r))
                                                            : std::string_view("serve"))
                      << "\n";
        }
        try {
            auto v = exigir_cadastro(ruim);
            std::cout << "  exigir_cadastro      -> devolveu " << *v << "\n";
        } catch (const cadastro_invalido& e) {
            std::cout << "  exigir_cadastro      -> lancou: " << e.what() << "\n";
        }
        try {
            exigir_primeira_linha("/nao/existe/cadastro.txt");
        } catch (const falha_de_acesso& e) {
            std::cout << " exigir_primeira_linha -> lancou: " << e.what()
                      << " (caminho=" << e.caminho()
                      << ", codigo=" << e.codigo().value() << ")\n";
        } catch (const erro_de_oficina& e) {  // pega qualquer folha da hierarquia
            std::cout << "  exigir_primeira_linha-> lancou: " << e.what() << "\n";
        }
    }

    std::cout << "vivos=" << totalVivos() << "\n";
    return 0;
}