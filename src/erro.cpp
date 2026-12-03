#include "oficina/erro.hpp"

#include <charconv>
#include <fstream>
#include <utility>
#include <vector>

#include "oficina/caminhao.hpp"
#include "oficina/carro.hpp"
#include "oficina/moto.hpp"

namespace oficina {

std::string_view descrever(recusa r) noexcept {
    switch (r) {
        case recusa::vazio:
            return "linha vazia";
        case recusa::campos_faltando:
            return "faltam campos no cadastro";
        case recusa::tipo_desconhecido:
            return "tipo de veiculo desconhecido";
        case recusa::placa_invalida:
            return "placa fora do formato AAA-9999";
        case recusa::numero_invalido:
            return "campo numerico invalido";
        case recusa::ano_fora_da_faixa:
            return "ano fora de 1950..2026";
    }
    return "?";
}

cadastro_invalido::cadastro_invalido(recusa motivo)
    : erro_de_oficina("cadastro invalido: " + std::string(descrever(motivo))),
      motivo_(motivo) {}

namespace {

std::string montar_msg_acesso(const fs::path& caminho, const std::error_code& ec) {
    return "nao foi possivel ler " + caminho.string() + ": " + ec.message();
}

std::vector<std::string_view> separar(std::string_view s) {
    std::vector<std::string_view> partes;
    std::size_t ini = 0;
    while (true) {
        const std::size_t fim = s.find(';', ini);
        if (fim == std::string_view::npos) {
            partes.push_back(s.substr(ini));
            return partes;
        }
        partes.push_back(s.substr(ini, fim - ini));
        ini = fim + 1;
    }
}

bool para_int(std::string_view t, int& saida) {
    if (t.empty()) {
        return false;
    }
    const auto r = std::from_chars(t.data(), t.data() + t.size(), saida);
    return r.ec == std::errc() && r.ptr == t.data() + t.size();
}

bool placa_ok(std::string_view p) {
    if (p.size() != 8 || p[3] != '-') {
        return false;
    }
    for (std::size_t i = 0; i < 3; ++i) {
        if (p[i] < 'A' || p[i] > 'Z') {
            return false;
        }
    }
    for (std::size_t i = 4; i < 8; ++i) {
        if (p[i] < '0' || p[i] > '9') {
            return false;
        }
    }
    return true;
}

}  // namespace

falha_de_acesso::falha_de_acesso(fs::path caminho, std::error_code ec)
    : erro_de_oficina(montar_msg_acesso(caminho, ec)),
      caminho_(std::move(caminho)),
      ec_(ec) {}

resultado_de_cadastro interpretar_cadastro(std::string_view linha) {
    // Toda a validacao acontece ANTES de construir qualquer veiculo.
    if (linha.empty()) {
        return recusa::vazio;
    }
    const auto campos = separar(linha);
    if (campos.size() < 4) {
        return recusa::campos_faltando;
    }
    const std::string_view tipo = campos[0];
    if (tipo != "carro" && tipo != "moto" && tipo != "caminhao") {
        return recusa::tipo_desconhecido;
    }
    if (tipo == "carro" && (campos.size() < 5 || campos[4].empty())) {
        return recusa::campos_faltando;
    }
    if (!placa_ok(campos[1])) {
        return recusa::placa_invalida;
    }
    int ano = 0;
    int parametro = 0;
    if (!para_int(campos[2], ano) || !para_int(campos[3], parametro) || parametro <= 0) {
        return recusa::numero_invalido;
    }
    if (ano < 1950 || ano > 2026) {
        return recusa::ano_fora_da_faixa;
    }

    std::string placa(campos[1]);
    if (tipo == "carro") {
        return std::unique_ptr<Veiculo>(
            std::make_unique<Carro>(std::move(placa), ano, parametro, std::string(campos[4])));
    }
    if (tipo == "moto") {
        return std::unique_ptr<Veiculo>(std::make_unique<Moto>(std::move(placa), ano, parametro));
    }
    return std::unique_ptr<Veiculo>(std::make_unique<Caminhao>(std::move(placa), ano, parametro));
}

std::unique_ptr<Veiculo> exigir_cadastro(std::string_view linha) {
    auto r = interpretar_cadastro(linha);
    if (const recusa* motivo = std::get_if<recusa>(&r)) {
        throw cadastro_invalido(*motivo);
    }
    return std::move(std::get<std::unique_ptr<Veiculo>>(r));
}

std::optional<std::string> ler_primeira_linha(const fs::path& caminho) {
    std::error_code ec;
    if (!fs::exists(caminho, ec) || ec) {
        return std::nullopt;
    }
    std::ifstream arq(caminho);
    if (!arq) {
        return std::nullopt;
    }
    std::string linha;
    std::getline(arq, linha);
    return linha;
}

std::string exigir_primeira_linha(const fs::path& caminho) {
    auto linha = ler_primeira_linha(caminho);
    if (!linha) {
        std::error_code ec;
        const bool existe = fs::exists(caminho, ec);
        if (!ec && !existe) {
            ec = std::make_error_code(std::errc::no_such_file_or_directory);
        } else if (!ec) {
            ec = std::make_error_code(std::errc::permission_denied);
        }
        throw falha_de_acesso(caminho, ec);
    }
    return *linha;
}

}  // namespace oficina