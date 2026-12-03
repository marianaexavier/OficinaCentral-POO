#pragma once

/*T4: contador de instancias como CRTP. Cada classe concreta herda de
  contador_de_instancias<ELA MESMA>; cada instanciacao e um tipo diferente,
  entao cada classe tem os seus proprios `vivos` e `criados`. */
/* Errar o parametro (por exemplo, contador_de_instancias<Veiculo> nas tres
   concretas) compila em silencio e faz os tres contarem no MESMO contador.*/

namespace oficina {

template <typename T>
class contador_de_instancias {
public:
    inline static int vivos = 0;
    inline static int criados = 0;

protected:
    /* Protegidos e NAO virtuais: esta base nao existe para ser usada por
       ponteiro, entao nao paga destrutor virtual (nem o vptr no objeto).*/
    contador_de_instancias() noexcept {
        ++vivos;
        ++criados;
    }

    // Copiar tambem e nascer.
    contador_de_instancias(const contador_de_instancias&) noexcept {
        ++vivos;
        ++criados;
    }

    // Atribuir nao cria nem destroi ninguem.
    contador_de_instancias& operator=(const contador_de_instancias&) noexcept {
        return *this;
    }

    ~contador_de_instancias() noexcept { --vivos; }
};

}