#pragma once

/* T1/T2/T3: Historico<T>, um historico de eventos de um tipo so. Antes de ser
   template, seriam duas classes copiadas: uma para custos de revisao (double)
   e outra para ocorrencias da oficina (texto).*/
// Toda a definicao mora aqui: quem instancia precisa ve-la.

#include <cstddef>
#include <iomanip>
#include <optional>
#include <sstream>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

namespace oficina {

template <typename T>
class Historico {
    // T2: restricoes na DEFINICAO, com a frase do projeto.
    static_assert(!std::is_reference_v<T>,
                  "Historico<T> guarda COPIAS dos eventos: um historico de "
                  "referencias apontaria para eventos que a oficina ja pode ter descartado");
    static_assert(!std::is_pointer_v<T>,
                  "Historico<T> nao guarda ponteiros: na Oficina quem possui "
                  "veiculos e o Patio (unique_ptr); um ponteiro cru no historico "
                  "deixaria a posse ambigua");
    static_assert(std::is_copy_constructible_v<T>,
                  "Historico<T>::ultimo() devolve uma COPIA do evento, para o "
                  "chamador nao mexer no registro interno: T precisa ser copiavel");

public:
    void registrar(T evento) { eventos_.push_back(std::move(evento)); }

    // E2: ausencia e resposta, nao erro. Historico vazio -> nullopt.
    [[nodiscard]] std::optional<T> ultimo() const {
        if (eventos_.empty()) {
            return std::nullopt;
        }
        return eventos_.back();
    }

    [[nodiscard]] std::size_t tamanho() const { return eventos_.size(); }

    // T3: o que resumir depende de T, decidido em compilacao.
    // Com `if` comum este metodo nao compilaria para nenhum dos dois T.
    [[nodiscard]] std::string resumo() const {
        std::ostringstream os;
        os << eventos_.size() << " registro(s)";
        if constexpr (std::is_arithmetic_v<T>) {
            double soma = 0.0;
            for (const T& e : eventos_) {
                soma += static_cast<double>(e);  // nao compila para std::string
            }
            os << ", soma " << std::fixed << std::setprecision(2) << soma;
        } else if constexpr (std::is_same_v<T, std::string>) {
            std::size_t letras = 0;
            for (const T& e : eventos_) {
                letras += e.size();  // nao compila para double
            }
            os << ", " << letras << " caractere(s) no total";
        }
        return os.str();
    }

private:
    std::vector<T> eventos_;
};

// O apelido mantem o caso comum curto.
using historico_de_custos = Historico<double>;
using historico_de_ocorrencias = Historico<std::string>;

}