#pragma once

// Bloco E: tratamento de erros da Oficina

//   optional -> ausencia e resposta (ler_primeira_linha, Historico::ultimo)
//   variant -> falha esperada, quem chama precisa do motivo (interpretar_cadastro)
//   excecao -> nao ha caminho a escolher (exigir_cadastro, exigir_primeira_linha)

#include <filesystem>
#include <memory>
#include <optional>
#include <stdexcept>
#include <string>
#include <string_view>
#include <system_error>
#include <variant>

#include "oficina/veiculo.hpp"

namespace oficina {

namespace fs = std::filesystem;

// E3: o motivo e enum class, para o switch de descrever() ser cobrado
// pelo compilador quando um motivo novo aparece.
enum class recusa {
    vazio,
    campos_faltando,
    tipo_desconhecido,
    placa_invalida,
    numero_invalido,
    ano_fora_da_faixa
};

std::string_view descrever(recusa r) noexcept;

// E1: hierarquia. A raiz deriva de runtime_error (que ja guarda o what()).
class erro_de_oficina : public std::runtime_error {
public:
    explicit erro_de_oficina(const std::string& msg) : std::runtime_error(msg) {}
};

// Folha de CONTEUDO: o texto existe e nao serve como cadastro.
class cadastro_invalido final : public erro_de_oficina {
public:
    explicit cadastro_invalido(recusa motivo);
    recusa motivo() const noexcept { return motivo_; }

private:
    recusa motivo_;  // dado estruturado, trivial de copiar (sem std::string)
};

// Folha de ACESSO: nao deu para chegar ao arquivo.
class falha_de_acesso final : public erro_de_oficina {
public:
    falha_de_acesso(fs::path caminho, std::error_code ec);
    const fs::path& caminho() const noexcept { return caminho_; }
    std::error_code codigo() const noexcept { return ec_; }

private:
    fs::path caminho_;
    std::error_code ec_;
};

// E3: promete RESPONDER se a linha serve.
// Formato: tipo;placa;ano;parametro[;combustivel]
//   carro;ABC-1234;2020;150;flex   moto;MOT-0001;2022;160   caminhao;CAM-7777;2015;8000
using resultado_de_cadastro = std::variant<std::unique_ptr<Veiculo>, recusa>;
resultado_de_cadastro interpretar_cadastro(std::string_view linha);

// E4: promete DEVOLVER um veiculo. Reaproveita a anterior; recusa vira excecao.
std::unique_ptr<Veiculo> exigir_cadastro(std::string_view linha);

// E2: arquivo ausente e resposta (nullopt), nao erro.
std::optional<std::string> ler_primeira_linha(const fs::path& caminho);

// Mesma situacao, outra promessa: sem arquivo nao ha o que devolver -> lanca.
std::string exigir_primeira_linha(const fs::path& caminho);

}